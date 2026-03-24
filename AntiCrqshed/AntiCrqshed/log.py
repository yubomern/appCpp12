# gui_logger.py
import tkinter as tk
from tkinter.scrolledtext import ScrolledText
import time
import threading

LOG_FILE = "log.txt"

class LogViewer(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("C++ Logger Viewer")
        self.geometry("600x400")

        # ScrolledText widget to display logs
        self.text_area = ScrolledText(self, state='disabled', wrap='word')
        self.text_area.pack(expand=True, fill='both')

        # Start the thread to update logs
        self.stop_flag = False
        self.update_thread = threading.Thread(target=self.update_logs, daemon=True)
        self.update_thread.start()

    def update_logs(self):
        last_pos = 0
        while not self.stop_flag:
            try:
                with open(LOG_FILE, 'r') as f:
                    f.seek(last_pos)
                    new_lines = f.read()
                    if new_lines:
                        self.text_area.configure(state='normal')
                        self.text_area.insert(tk.END, new_lines)
                        self.text_area.see(tk.END)
                        self.text_area.configure(state='disabled')
                    last_pos = f.tell()
            except FileNotFoundError:
                pass
            time.sleep(0.5)

    def on_close(self):
        self.stop_flag = True
        self.destroy()

if __name__ == "__main__":
    app = LogViewer()
    app.protocol("WM_DELETE_WINDOW", app.on_close)
    app.mainloop()