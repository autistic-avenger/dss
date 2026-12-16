# Operating Systems Lab Manual Programs

This repository contains the six C programs from the Operating Systems Laboratory manual.

## Programs

1. `exp1.c` — file handling with Linux system calls and the C standard library
2. `exp2.c` — process level versus thread level concurrency and a shared counter race
3. `exp3.c` — restrict process execution to CPU 0 and CPU 1
4. `exp4.c` — Linux kernel module that exposes jiffies through `/proc/hello_kernel`
5. `exp5.c` — deadlock avoidance using the Banker's Algorithm
6. `exp6.c` — memory management with fixed partitioning

## Download all files with one curl command

Download the complete repository as a ZIP archive:

```bash
curl -fL https://github.com/autistic-avenger/dss/archive/refs/heads/main.zip -o os-lab-manual-codes.zip
```

Extract the ZIP to get all six programs and this README. The archive tracks the latest `main` branch.

## Compile and run

Run the user space programs on Linux with GCC:

```bash
gcc exp1.c -o exp1
gcc exp2.c -o exp2 -pthread
gcc exp3.c -o exp3
gcc exp5.c -o exp5
gcc exp6.c -o exp6
```

Experiment 3 needs CPU 0 and CPU 1 to be available to the process. Experiment 4 builds against the headers for the running Linux kernel and requires root privileges to load:

```bash
make -C /lib/modules/$(uname -r)/build M="$PWD" modules
sudo insmod exp4.ko
cat /proc/hello_kernel
sudo rmmod exp4
```

Build or clean Experiment 4 with the Makefile:

```make
make
make clean
```

The threaded counter intentionally has a data race to demonstrate lost updates. Its final value is not guaranteed.
