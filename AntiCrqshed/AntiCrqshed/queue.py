import threading
import queue
import time
import random

# Thread-safe queue
task_queue = queue.Queue()

# Producer function: put tasks into the queue
def producer(num_tasks):
    for i in range(1, num_tasks + 1):
        task = f"Task-{i}"
        print(f"[Producer] Adding {task}")
        task_queue.put(task)
        time.sleep(0.1)  # simulate task creation delay

# Consumer function: process tasks
def consumer(consumer_id):
    while True:
        try:
            task = task_queue.get(timeout=3)  # wait max 3s for a task
        except queue.Empty:
            print(f"[Consumer-{consumer_id}] No more tasks, exiting.")
            break
        print(f"[Consumer-{consumer_id}] Processing {task}")
        time.sleep(random.uniform(0.2, 0.5))  # simulate processing
        task_queue.task_done()
        print(f"[Consumer-{consumer_id}] Finished {task}")

# Example: run tasks in series (single consumer)
def run_series():
    print("=== Running tasks in series ===")
    producer(5)
    consumer(1)

# Example: run tasks in parallel (multi-threaded)
def run_parallel():
    print("=== Running tasks in parallel ===")
    num_consumers = 3

    # Start producer thread
    prod_thread = threading.Thread(target=producer, args=(10,))
    prod_thread.start()

    # Start consumer threads
    consumers = []
    for i in range(num_consumers):
        t = threading.Thread(target=consumer, args=(i+1,))
        t.start()
        consumers.append(t)

    # Wait for producer to finish
    prod_thread.join()

    # Wait for all tasks to be done
    task_queue.join()

    # Wait for consumers to exit
    for t in consumers:
        t.join()

if __name__ == "__main__":
    # Run series example
    run_series()

    print("\n" + "="*50 + "\n")

    # Run parallel example
    run_parallel()