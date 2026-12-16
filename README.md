# Operating Systems Lab Manual Programs

This repository contains the six C programs from the Operating Systems Laboratory manual.

## Programs

1. `Exp1_FileHandling.c` — file handling with Linux system calls and the C standard library
2. `Exp2_Concurrency.c` — process level versus thread level concurrency and a shared counter race
3. `Exp3_CPuaffinity.c` — restrict process execution to CPU 0 and CPU 1
4. `Exp4_KernelModule.c` — Linux kernel module that exposes jiffies through `/proc/hello_kernel`
5. `Exp5_BankersAlgorithm.c` — deadlock avoidance using the Banker's Algorithm
6. `Exp6_FixedPartitioning.c` — memory management with fixed partitioning

## Download all files with one curl command

Download the complete repository as a ZIP archive:

```bash
curl -fL https://github.com/autistic-avenger/dss/archive/refs/heads/main.zip -o os-lab-manual-codes.zip
```

Extract the ZIP to get all six programs and this README. The archive tracks the latest `main` branch.

## Compile and run

Run the user space programs on Linux with GCC:

```bash
gcc Exp1_FileHandling.c -o Exp1_FileHandling
gcc Exp2_Concurrency.c -o Exp2_Concurrency -pthread
gcc Exp3_CPuaffinity.c -o Exp3_CPuaffinity
gcc Exp5_BankersAlgorithm.c -o Exp5_BankersAlgorithm
gcc Exp6_FixedPartitioning.c -o Exp6_FixedPartitioning
```

Experiment 3 needs CPU 0 and CPU 1 to be available to the process. Experiment 4 builds against the headers for the running Linux kernel and requires root privileges to load:

```bash
make -C /lib/modules/$(uname -r)/build M="$PWD" modules
sudo insmod Exp4_KernelModule.ko
cat /proc/hello_kernel
sudo rmmod Exp4_KernelModule
```

Use this Makefile when building Experiment 4:

```make
obj-m += Exp4_KernelModule.o
```

The threaded counter intentionally has a data race to demonstrate lost updates. Its final value is not guaranteed.
