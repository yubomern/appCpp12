import socket
import threading
import queue
import time

# ─── Read config file ───────────────────────────────
CONFIG_FILE = "config.txt"
HOST = "127.0.0.1"
PORT = 8086

with open(CONFIG_FILE, 'r') as f:
    for line in f:
        if line.startswith("HOST"):
            HOST = line.strip().split("=")[1]
        elif line.startswith("PORT"):
            PORT = int(line.strip().split("=")[1])

print(f"Configured HOST={HOST}, PORT={PORT}")

# ─── Thread-safe queue for messages ───────────────
message_queue = queue.Queue()

# ─── TCP Server ───────────────────────────────────
def handle_client(client_sock, addr):
    print(f"[Server] New connection from {addr}")
    while True:
        try:
            data = client_sock.recv(1024)
            if not data:
                break
            message = data.decode()
            print(f"[Server] Received: {message}")
            # Push to queue for processing
            message_queue.put((addr, message))
            # Echo back
            client_sock.sendall(f"ACK: {message}".encode())
        except ConnectionResetError:
            break
    client_sock.close()
    print(f"[Server] Connection closed: {addr}")

def server():
    server_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server_sock.bind((HOST, PORT))
    server_sock.listen(5)
    print(f"[Server] Listening on {HOST}:{PORT}")

    while True:
        client_sock, addr = server_sock.accept()
        threading.Thread(target=handle_client, args=(client_sock, addr), daemon=True).start()

# ─── Message processor ─────────────────────────────
def process_messages():
    while True:
        try:
            addr, msg = message_queue.get(timeout=1)
            print(f"[Processor] Processing from {addr}: {msg}")
            time.sleep(0.5)  # simulate processing delay
            message_queue.task_done()
        except queue.Empty:
            continue

# ─── TCP Client ───────────────────────────────────
def client_send_messages():
    client_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client_sock.connect((HOST, PORT))
    print(f"[Client] Connected to {HOST}:{PORT}")
    for i in range(1, 6):
        msg = f"Hello {i}"
        print(f"[Client] Sending: {msg}")
        client_sock.sendall(msg.encode())
        data = client_sock.recv(1024)
        print(f"[Client] Received: {data.decode()}")
        time.sleep(1)
    client_sock.close()
    print("[Client] Connection closed")

# ─── Main ────────────────────────────────────────
if __name__ == "__main__":
    # Start server thread
    threading.Thread(target=server, daemon=True).start()
    # Start message processor thread
    threading.Thread(target=process_messages, daemon=True).start()

    # Give server a second to start
    time.sleep(1)

    # Start client (can also be another script)
    client_send_messages()

    # Keep main thread alive while server & processor run
    while True:
        time.sleep(1)