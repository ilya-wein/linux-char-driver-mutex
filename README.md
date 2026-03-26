# Simple Linux Character Driver

A lightweight Linux kernel module that implements a virtual character device for safe data exchange between user space and kernel space. This project demonstrates fundamental driver concepts, including memory isolation, mutex-based concurrency control, and file operations.

## Features
* Memory Isolation: Safely copies data between User RAM and Kernel RAM using `copy_to_user` and `copy_from_user`.
* Thread Safety: Implements a Mutex lock to ensure the device is accessed by only one process at a time, preventing race conditions.
* Persistence: Stores a single message (up to 255 bytes) in kernel memory until overwritten or the module is unloaded.
* Validation Suite: Includes a Python-based test script to verify Mutex behavior and EBUSY error handling across multiple processes.

## Files
* `simple_driver.c`: The kernel module source code.
* `test_mutex.py`: Multiprocessing test script to verify thread-safe device access.
* `Makefile`: Standard kbuild script for compiling the module.

## Installation and Usage

1. Build the Module:

```bash
make
```

2. Load the Driver:

```bash
sudo insmod simple_driver.ko
```

3. Create the Device Node: 
Check the assigned major number in the kernel log

```bash
dmesg | tail
```

Then create the node (replace MAJOR with number from dmesg)

```bash
sudo mknod /dev/simple_driver c MAJOR 0
```

4. Set Permissions: 

```bash
sudo chmod 666 /dev/simple_driver
```

5. Basic Operation:
In order to store data in kernel space

```bash
echo "This will be stored in kernel space" > /dev/simple_driver
```

To retrieve data from kernel space

```bash
cat /dev/simple_driver
```

6. Running the Test Suite:
Ensure device node exists then

```bash
python3 test_mutex.py
```

7. Clean Up:

```bash
sudo rmmod simple_driver
sudo rm /dev/simple_driver
make clean
```

## Author
* Ilya
