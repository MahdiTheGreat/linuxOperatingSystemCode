# Linux Operating System Architecture & Systems Programming

[![Language: C](https://img.shields.io/badge/Language-C-00599C.svg?logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform: Linux](https://img.shields.io/badge/Platform-Linux-FCC624.svg?logo=linux&logoColor=black)](https://www.kernel.org/)
[![OS Lab: Amirkabir University of Technology](https://img.shields.io/badge/AUT-OS%20Lab-blue.svg)](https://aut.ac.ir/)

A comprehensive systems programming repository covering core Linux operating system mechanisms, including loadable kernel module (LKM) development, process scheduling simulations, high-performance inter-process communication (IPC) via shared memory, process synchronization with POSIX semaphores, and custom user-space command utilities. Based on the Operating Systems Laboratory curriculum at Amirkabir University of Technology (Tehran Polytechnic).

---

## 📂 Laboratory Modules & Systems Architecture

```text
linuxOperatingSystemCode/
├── explanation.pdf                                                          # Comprehensive OS Laboratory manual (Amirkabir University of Technology)
├── createAcommandWithAmodule/                                               # Lab 1 & 3: Custom Linux commands & system utilities
│   ├── charSearch.c                                                         # Character frequency and occurrence search utility
│   ├── printLinesXtoY.c                                                     # File range inspection utility (lines X to Y)
│   ├── reverseDigitsAndCalculateSum.c                                       # Digit reversal and arithmetic accumulation
│   └── shapePrint.c                                                         # Terminal pattern generator
├── histogramCreatorSerialAndParallelWithInterprocessCommunicationAndShmid/  # Lab 4: IPC, Shared Memory & Parallelization
│   ├── serial5000.c / serial50000.c / serial500000.c                       # Baseline single-process sequential histogram generation
│   ├── par5000v2.c / par50000.c / par500000.c                              # Parallelized multi-process histogram with POSIX shm (shmget, shmat)
│   └── test1.c ... test6.c                                                  # IPC synchronization benchmarks and race condition tests
├── moduleCreation for linkListCreation and traverse/                       # Lab 2: Loadable Kernel Modules (LKM) & Kernel Data Structures
│   ├── moduleHelloTest.c / moduleTest.c                                     # Basic kernel module initialization (`init_module`, `cleanup_module`)
│   ├── linkedListTest.c / linkedListTestV2.c                                # In-kernel dynamic linked list allocation and traversal
│   ├── lltest1.c / lltest2.c                                                # Kernel space data structure manipulation
│   ├── create_list.c                                                        # User-space list creation feeder
│   └── Makefile *                                                           # Kernel module compilation Makefiles (`KDIR`, `obj-m`)
├── processSchedulerAndAvgWaitingTimeAndAccessTimeAndExecutionTimeCalculator/ # Lab 6: CPU Scheduling Algorithms & Metrics
│   ├── scheduler.c                                                          # CPU process scheduler simulation
│   └── schedulerV2.c                                                        # Advanced scheduling computing Average Waiting Time (AWT), Turnaround/Access Time, and Execution Time
└── readersWritersProblemWithSemaphor/                                       # Lab 5: Process Synchronization & Concurrency
    ├── readerAndWritersProblemWithMultipyReadersAndOneWriterv1.c            # Classic Readers-Writers problem (multiple readers, single writer with semaphore mutex)
    ├── readerAndWritersProblemWithMultipyReadersAndOneWriterv2.c            # Priority & starvation mitigation variants
    └── readerAndWritersProblemWithMultipyReadersAndWriters.c                # General synchronization supporting concurrent readers and writers
```

---

## 🛠️ Detailed Module Breakdown

### 1. Inter-Process Communication & Shared Memory Benchmarking (`histogramCreator...`)
- **Shared Memory Segments:** Utilizes POSIX shared memory primitives (`shmget`, `shmat`, `shmdt`, `shmctl`) to share large integer arrays across forked processes (`fork()`).
- **Parallel Histogram Computation:** Partitions input arrays of varying magnitudes ($5,000$, $50,000$, and $500,000$ integers) across child processes to compute frequency histograms concurrently.
- **Performance Profiling:** Benchmarks sequential execution against multi-process shared-memory implementations, analyzing synchronization overhead, memory locality, and parallel speedup.

### 2. Linux Kernel Module (LKM) Development (`moduleCreation...`)
- **Kernel Space Execution:** Builds loadable kernel modules inserted into the running Linux kernel using `insmod` / `rmmod` and inspected via `dmesg`.
- **In-Kernel Data Structures:** Implements kernel-space dynamic linked list memory allocation (`kmalloc`, `kfree`) and traversal using kernel pointers and logging utilities (`printk(KERN_INFO ...)`).
- **Automated Kernel Build:** Configured with specialized kernel Makefiles targeting `/lib/modules/$(uname -r)/build`.

### 3. CPU Process Scheduling & Queue Metrics (`processScheduler...`)
- **Scheduling Simulation:** Simulates operating system process scheduling disciplines (FCFS, SJF, Priority, Round Robin).
- **Performance Evaluation:** Computes standard OS queueing performance indicators:
  - **Average Waiting Time (AWT):** Total time processes spend in the ready queue.
  - **Turnaround / Access Time:** Duration from process submission to complete termination.
  - **Total Execution Time:** Net CPU burst utilization.

### 4. Concurrency & Readers-Writers Synchronization (`readersWritersProblem...`)
- **Semaphore Primitives:** Enforces critical section mutual exclusion using POSIX semaphores (`sem_t`, `sem_init`, `sem_wait`, `sem_post`).
- **Reader-Preference vs. Writer-Preference:** Implements the First and Second Readers-Writers problems, evaluating trade-offs between reader throughput and writer starvation.
- **Multi-Reader & Multi-Writer Coordination:** Coordinates shared buffer access among concurrent reader threads and writer threads without race conditions or deadlocks.

### 5. Custom Linux Utilities & User-Space Commands (`createAcommandWithAmodule`)
- **String & File Manipulation:** User-space command utilities implementing custom character indexing (`charSearch.c`), bounded file slice printing (`printLinesXtoY.c`), and numerical digit transformation (`reverseDigitsAndCalculateSum.c`).

---

## 🚀 Building & Running

### User-Space Utilities & Concurrency Programs
Compile with `gcc`:
```bash
# Compile and run Readers-Writers solution
gcc -pthread readersWritersProblemWithSemaphor/readerAndWritersProblemWithMultipyReadersAndWriters.c -o rw
./rw

# Compile and run Parallel Histogram with Shared Memory
gcc histogramCreatorSerialAndParallelWithInterprocessCommunicationAndShmid/par50000.c -o par50000
./par50000

# Compile and run Process Scheduler
gcc processSchedulerAndAvgWaitingTimeAndAccessTimeAndExecutionTimeCalculator/scheduler.c -o scheduler
./scheduler
```

### Linux Kernel Modules
Build using the system's kernel headers:
```bash
cd "moduleCreation for linkListCreation and traverse"
make -f "Makefile ModuleTest"
sudo insmod moduleTest.ko
dmesg | tail -n 10
sudo rmmod moduleTest
```
