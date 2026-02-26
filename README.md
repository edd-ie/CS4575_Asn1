# Assignment 1: OpenMP Matrix Multiplication

## CS4575/CS6025: Parallel Computing

### 1. Project Overview

This project implements square matrix multiplication ($C = A \times B$) using various OpenMP parallelization strategies, including work-sharing loops, task-based decomposition, and SIMD vectorization.

### 2. Compilation

To compile the program using the provided Makefile, run:

```Bash
make
```

_Note: This uses gcc with the -O3 optimization flag and -fopenmp for parallel support._

### 3. Usage

The executable accepts two arguments: Matrix Dimension ($N$) and Execution Mode.

```Bash
./Asn1 <N> <mode>
```

Execution Modes:

- 0 - Serial Baseline (Triple Loop)
- 1 - Threaded: Standard parallel for (Dynamic Scheduling)
- 2 - Threaded: Nested Loops with collapse(2)
- 3 - Synchronization: Atomic vs Critical Checksum Comparison
- 4 - Tasking: Explicit omp task with Row-Blocking
- 5 - SIMD: Single-threaded Vectorization
- 6 - Hybrid: parallel for simd (Threads + Vectorization)

### 4. Automation with Makefile

You can use the following make targets to run specific modes with the default $N=512$:

- Run Mode 0: `make run0`
- Run Mode 1: `make run1`
- Run Mode 2: `make run2`
- Run Mode 3: `make run3`
- Run Mode 4: `make run4`
- Run Mode 5: `make run5`
- Run Mode 6: `make run6`

**Memory Leak Verification**

To ensure proper allocation and deallocation of matrices:

```Bash
make memcheck
```

**Cleanup**

To remove the compiled binary:

```Bash
make clean
```

### 5. Experimental Setup

```
Architecture:             x86_64
  CPU op-mode(s):         32-bit, 64-bit
  Address sizes:          39 bits physical, 48 bits virtual
  Byte Order:             Little Endian

CPU(s):                   8
  On-line CPU(s) list:    0-7
  Model name:             Intel(R) Core(TM) i5-8250U CPU @ 1.60GHz
    CPU family:           6
    Model:                142
    Thread(s) per core:   2
    Core(s) per socket:   4
    Socket(s):            1
    Stepping:             10
    BogoMIPS:             3599.99

Virtualization features:
  Hypervisor vendor:      Microsoft
  Virtualization type:    full

Caches (sum of all):
  L1d:                    128 KiB (4 instances)
  L1i:                    128 KiB (4 instances)
  L2:                     1 MiB (4 instances)
  L3:                     6 MiB (1 instance)

NUMA:
  NUMA node(s):           1
  NUMA node0 CPU(s):      0-7
```

### 6. Performance Methodology

All results reported in the `report.pdf` are calculated as the average of 10 runs, with the first "cold" run discarded to ensure cache consistency and timing accuracy.
