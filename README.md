
# OS Simulator (ossim_sierra)

A multi-threaded operating system simulator implementing CPU scheduling, memory management with virtual paging, process control, and system call handling.

## Overview

This project simulates a multi-processor operating system with the following capabilities:

- **Multi-CPU Simulation**: Supports configurable number of CPUs executing processes concurrently
- **Multi-Level Queue (MLQ) Scheduling**: Priority-based process scheduling with 140 priority levels
- **Memory Management**: Virtual memory system with 2-level hierarchical page tables and paging
- **System Calls**: Execute privileged operations (process termination, memory info, system call listing)
- **Process Lifecycle**: Full process management from creation to termination with instruction execution
- **Custom Instruction Set**: CALC, ALLOC, FREE, READ, WRITE, and SYSCALL operations

## Architecture

### System Architecture Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                    OS SIMULATOR (ossim_sierra)                   │
├─────────────────────────────────────────────────────────────────┤
│                                                                   │
│  ┌────────────────────────────────────────────────────────────┐  │
│  │              Process Management Layer                       │  │
│  ├────────────────────────────────────────────────────────────┤  │
│  │  • Multi-Level Queue Scheduler (140 priority levels)       │  │
│  │  • Process Control Blocks (PCB)                            │  │
│  │  • Ready Queue / Run Queue                                 │  │
│  └────────────────────────────────────────────────────────────┘  │
│                          ▲                                        │
│                          │ process dispatch                       │
│                          ▼                                        │
│  ┌────────────────────────────────────────────────────────────┐  │
│  │                    CPU Layer                               │  │
│  ├────────────────────────────────────────────────────────────┤  │
│  │  CPU 0 ◄────────►   CPU 1 ◄────────►   CPU N              │  │
│  │  (Thread)           (Thread)          (Thread)             │  │
│  │    │                  │                  │                 │  │
│  │    └──────────────────┼──────────────────┘                 │  │
│  │                       │ instruction fetch/execute           │  │
│  │                       ▼                                     │  │
│  │    ┌────────────────────────────────────┐                  │  │
│  │    │  Memory Access / System Call       │                  │  │
│  │    └────────────────────────────────────┘                  │  │
│  └────────────────────────────────────────────────────────────┘  │
│                          ▲                                        │
│                          │ memory request                         │
│                          ▼                                        │
│  ┌────────────────────────────────────────────────────────────┐  │
│  │            Memory Management Layer                         │  │
│  ├────────────────────────────────────────────────────────────┤  │
│  │                                                             │  │
│  │  Virtual Memory (2-level page tables)                       │  │
│  │        ▼                                                    │  │
│  │  ┌──────────────────────────────────┐                      │  │
│  │  │  Physical RAM                    │                      │  │
│  │  │  (Real memory pages)             │                      │  │
│  │  └──────────────────────────────────┘                      │  │
│  │        ▼                                                    │  │
│  │  ┌──────────────────────────────────┐                      │  │
│  │  │  Swap Space (on disk)            │                      │  │
│  │  │  (Paging support)                │                      │  │
│  │  └──────────────────────────────────┘                      │  │
│  │                                                             │  │
│  └────────────────────────────────────────────────────────────┘  │
│                                                                   │
└─────────────────────────────────────────────────────────────────┘
```

### Multi-Level Queue Scheduling

```
Priority Level 0  ┌─────────┐
(Highest)         │ Process │◄──── time_slot * (MAX_PRIO - 0) = time_slot * 140
                  └─────────┘

Priority Level 1  ┌─────────┐
                  │ Process │◄──── time_slot * (MAX_PRIO - 1) = time_slot * 139
                  └─────────┘

                     ...

Priority Level 139 ┌─────────┐
(Lowest)           │ Process │◄──── time_slot * (MAX_PRIO - 139) = time_slot * 1
                   └─────────┘

Each priority level has its own queue and time slot allocation.
Higher priority processes get more CPU time per scheduling cycle.
```

### Virtual Memory Address Translation (2-Level Page Table)

```
Virtual Address (20 bits)
┌────────────────────────────┐
│ 5-bit  │ 5-bit  │ 10-bit   │
│ Seg-1  │ Seg-2  │ Offset   │
└────────┬────────┴──────────┘
         │ (Page Table Lookup)
         ▼
First Level Page Table (32 entries)
┌──────────────────────┐
│ [0] ──► Ptr to L2    │
│ [1] ──► Ptr to L2    │ (5-bit index)
│ [2] ──► Ptr to L2    │
│  ...                 │
│ [31] ──► Ptr to L2   │
└─────────┬────────────┘
          │
          ▼
Second Level Page Table (32 entries)
┌──────────────────────┐
│ [0] ──► Physical Pg  │
│ [1] ──► Physical Pg  │ (5-bit index)
│ [2] ──► Physical Pg  │
│  ...                 │
│ [31] ──► Physical Pg │
└──────────────────────┘
          │
          ▼
Physical Memory (Page Size: 1KB)
```

## Building the Project

### Prerequisites
- GCC compiler
- POSIX threads support (pthreads)
- Linux/Unix-like environment (or WSL on Windows)

### Build Instructions

```bash
# Build the OS simulator
make clean
make

# This produces the 'os' executable
```

### Clean Build

```bash
make clean
```

## Running the Simulator

### Basic Usage

```bash
./os <input_config_file>
```

### Input File Format

Input files specify the OS configuration and processes to load:

```
<num_cpus> <num_processes> <time_slot_size>
<mem_ram_size> <total_swap_size> <swap_0_size> <swap_1_size> <swap_2_size>
<start_time> <process_name> <priority>
```

### Available Input Scenarios

The `input/` directory contains pre-configured test cases:

| Input File | Description |
|------------|-------------|
| `os_1_singleCPU_mlq` | Single CPU with MLQ scheduling |
| `os_1_singleCPU_mlq_paging` | Single CPU with MLQ + paging |
| `os_0_mlq_paging` | Multi-CPU with MLQ + paging |
| `os_1_mlq_paging` | Standard MLQ with paging scenario |
| `os_sc` | System call demonstration |
| `os_syscall` | System call execution |
| `sched` | Scheduler demonstration |

## Demo Examples

### Demo 1: Basic Scheduling (Single CPU, No Paging)

```bash
./os input/os_1_singleCPU_mlq
```

**Expected Output:**
```
Time slot   0
ld_routine
Time slot   1
...
	Loaded a process at input/proc/p0s, PID: 1 PRIO: 10
	CPU 0: Dispatched process  1
Time slot   2
	CPU 0: Put process  1 to run queue
	CPU 0: Dispatched process  2
...
	CPU 0: Processed  1 has finished
```

**What This Demonstrates:**
- Process loading over time
- CPU dispatch of processes
- Process execution and completion
- MLQ scheduling with different priorities

### Demo 2: Multi-CPU System with Paging

```bash
./os input/os_1_mlq_paging
```

**Expected Output:**
```
Time slot   0
ld_routine
Time slot   1
	CPU 0: Dispatched process  1
	CPU 1: Dispatched process  2
...
	Loaded a process at input/proc/p2s, PID: 3 PRIO: 5
	CPU 0: Put process  1 to run queue
	CPU 1: Put process  2 to run queue
...
```

**What This Demonstrates:**
- Multiple CPUs running concurrently
- Process scheduling across multiple processors
- Memory allocation and paging behavior
- Process preemption and context switching

### Demo 3: System Call Execution

```bash
./os input/os_sc
```

**What This Demonstrates:**
- Execution of system calls within processes
- Privileged operations (process termination, memory information)
- System call handling and interception

### Demo 4: Small Memory System (1KB Pages)

```bash
./os input/os_1_mlq_paging_small_1K
```

**What This Demonstrates:**
- Small page size impacts on paging frequency
- Memory pressure and page swapping
- Virtual memory under constrained conditions

## Process Definition Format

Process files define the instruction sequence for a process:

```
<num_instructions> <process_priority>
instruction_1
instruction_2
...
instruction_n
```

### Instruction Set

| Instruction | Format | Description |
|------------|--------|-------------|
| `calc` | `calc` | CPU-only calculation operation (no memory access) |
| `alloc` | `alloc <size> <var_id>` | Allocate memory block of `size` bytes, store at `var_id` |
| `free` | `free <var_id>` | Free memory block at `var_id` |
| `read` | `read <var_id> <offset> <size>` | Read `size` bytes from `var_id` at `offset` |
| `write` | `write <var_id> <offset> <size>` | Write `size` bytes to `var_id` at `offset` |
| `syscall` | `syscall` | Execute system call |

### Example Process File (`input/proc/p0s`)

```
14 10
calc
alloc 300 0
alloc 300 4
free 0
alloc 100 1
write 100 1 20
read 1 20 20
write 102 2 20
read 2 20 20
write 103 3 20
read 3 20 20
calc
free 4
calc
```

This process:
- Performs 14 instructions at priority 10
- Allocates and frees memory blocks
- Performs read/write operations
- Includes calculation operations

## Output Format

The simulator outputs real-time execution events:

```
Time slot N              # Current simulation time
CPU X: Dispatched process P    # CPU X starts executing process P
CPU X: Put process P to run queue   # Process P completes its time slot, goes back to queue
CPU X: Processed P has finished     # Process P completed all instructions
Loaded a process at <path>, PID: P PRIO: <priority>
```

## Key Features

### 1. Process Scheduling
- **Algorithm**: Multi-Level Queue (MLQ)
- **Priority Levels**: 0-139 (0 = highest)
- **Time Quantum**: Adaptive per priority level
- **Stateful Scheduling**: Maintains state across scheduling cycles

### 2. Memory Management
- **Virtual Memory**: 20-bit address space (1MB logical memory)
- **Page Size**: 1024 bytes (10-bit offset)
- **Page Table Levels**: 2-level hierarchical structure
- **Paging**: Swap space support for page migration
- **Memory Operations**: Allocation, deallocation, read, write

### 3. CPU Execution
- **Multi-CPU Support**: Up to multiple concurrent CPUs (configurable)
- **Thread-Based**: Each CPU runs as separate POSIX thread
- **Synchronized**: Thread-safe queue operations using mutexes

### 4. System Calls
- **sys_killall**: Terminate all processes
- **sys_listsyscall**: List all system calls
- **sys_mem**: Get process memory information

## File Structure

```
ossim_sierra/
├── src/                    # Source files
│   ├── os.c               # Main OS simulator
│   ├── sched.c            # Scheduler implementation
│   ├── cpu.c              # CPU simulation
│   ├── mem.c              # Memory management
│   ├── mm-vm.c            # Virtual memory
│   ├── mm-memphy.c        # Physical memory
│   ├── paging.c           # Paging system
│   ├── loader.c           # Process loader
│   ├── syscall.c          # System calls
│   └── ...
├── include/               # Header files
│   ├── common.h           # Common structures
│   ├── sched.h            # Scheduler interface
│   ├── cpu.h              # CPU interface
│   ├── mem.h              # Memory interface
│   ├── mm.h               # Memory management
│   └── ...
├── input/                 # Test cases
│   ├── os_*               # Configuration files
│   └── proc/              # Process definitions
├── output/                # Output results
├── obj/                   # Object files (build artifact)
├── build/                 # Build directory
└── Makefile
```

## Compilation Flags

The project supports conditional compilation:

- `MLQ_SCHED`: Enable Multi-Level Queue scheduling
- `MM_PAGING`: Enable paging support

These are typically pre-defined in the header files and can be modified for different configurations.

## Performance Considerations

1. **Context Switching**: Overhead from switching between processes
2. **Page Faults**: Occur when accessing non-resident pages
3. **Lock Contention**: Scheduler uses mutex for queue synchronization
4. **Memory Pressure**: Paging occurs when physical memory is exhausted

## Troubleshooting

### Build Issues
- Ensure GCC and pthread development libraries are installed
- Check that all header files are in the `include/` directory
- Verify Makefile paths match your directory structure

### Runtime Issues
- **Process stuck**: Check input file format and process definitions
- **Memory errors**: Verify process allocation/deallocation pairs
- **Incorrect scheduling**: Confirm priority values in input files

## Testing

Run all pre-configured test cases:

```bash
./os input/os_1_singleCPU_mlq
./os input/os_1_singleCPU_mlq_paging
./os input/os_0_mlq_paging
./os input/os_1_mlq_paging
./os input/os_1_mlq_paging_small_1K
./os input/os_1_mlq_paging_small_4K
./os input/os_sc
./os input/os_syscall
```

Compare output with corresponding files in `output/` directory:
```bash
./os input/os_1_singleCPU_mlq > /tmp/output.txt
diff /tmp/output.txt output/os_1_singleCPU_mlq.output
```

## Learning Outcomes

This project demonstrates:
- Operating system design and architecture
- Process scheduling algorithms (MLQ)
- Virtual memory management (paging)
- CPU scheduling and context switching
- Memory protection and isolation
- Multi-threading and synchronization
- System call interface and implementation

---

**Created**: 2024 - CO2018 Operating Systems Course Assignment
**Group**: 2
