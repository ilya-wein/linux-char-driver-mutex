import os
import errno
import multiprocessing

DEVICE_PATH = "/dev/simple_driver"


def hold_device(ready_event, duration):
    print(f"[Process 1] Attempting to open {DEVICE_PATH}...")
    try:
        with open(DEVICE_PATH, 'w') as f:
            print("[Process 1] Success! Mutex locked. Holding for {}s...".format(duration))
            f.write("Hello from the locker!")
            ready_event.set()
            import time; time.sleep(duration)
        print("[Process 1] Closing device and releasing Mutex.")
    except Exception as e:
        print(f"[Process 1] Error: {e}")
        ready_event.set()


def try_access_device(ready_event):
    ready_event.wait()
    print("[Process 2] Attempting to open device while busy...")
    try:
        with open(DEVICE_PATH, 'r') as f:
            print("[Process 2] Error: Opened device unexpectedly!")
    except OSError as e:
        if e.errno == errno.EBUSY:
            print("[Process 2] Success! Received 'Device or resource busy' (EBUSY).")
        else:
            print(f"[Process 2] Received unexpected error: {e}")


if __name__ == "__main__":
    if not os.path.exists(DEVICE_PATH):
        print(f"Error: {DEVICE_PATH} not found. Did you insmod and mknod?")
        exit(1)

    ready_event = multiprocessing.Event()

    p1 = multiprocessing.Process(target=hold_device, args=(ready_event, 5))
    p2 = multiprocessing.Process(target=try_access_device, args=(ready_event,))

    p1.start()
    p2.start()

    p1.join()
    p2.join()
    print("\nMutex test complete.")
