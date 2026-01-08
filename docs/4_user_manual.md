# User Manual

## Table of Contents

1. [Introduction](#1-introduction)
2. [Getting Started](#2-getting-started)
3. [Memory Allocator Guide](#3-memory-allocator-guide)
4. [Cache Simulator Guide](#4-cache-simulator-guide)
5. [Common Use Cases](#5-common-use-cases)
6. [Tips and Best Practices](#6-tips-and-best-practices)
7. [Command Quick Reference](#7-command-quick-reference)

---

## 1. Introduction

The Memory Management Simulator is an educational tool that demonstrates:
- How operating systems manage memory allocation
- How CPU caches improve performance
- Impact of different allocation strategies
- Effects of memory fragmentation

---

## 2. Getting Started

### 2.1 Prerequisites

- Compiled executables (see `2_build_instructions.md`)
- Basic command-line knowledge
- Understanding of hexadecimal notation (helpful but not required)

### 2.2 Starting the Simulators

**Memory Allocator:**
```powershell
.\bin\memsim.exe
```

**Cache Simulator:**
```powershell
.\bin\cachesim.exe
```

### 2.3 Interface Overview

Both simulators use a command-line interface:
```
> [command] [arguments]
```

Type `help` to see available commands.
Type `exit` to quit.

---

## 3. Memory Allocator Guide

### 3.1 Basic Commands

#### **Initialize Memory**
```
init <size> <strategy>
```

**Parameters:**
- `size`: Total memory in bytes (e.g., 1024, 2048)
- `strategy`: `first`, `best`, or `worst`

**Examples:**
```
> init 1024 first     # 1 KB with First Fit
> init 2048 best      # 2 KB with Best Fit
> init 4096 worst     # 4 KB with Worst Fit
```

---

#### **Allocate Memory**
```
malloc <size>
```

**Parameters:**
- `size`: Bytes to allocate

**Examples:**
```
> malloc 100          # Allocate 100 bytes
> malloc 256          # Allocate 256 bytes
```

**Output:**
```
Allocated: Block ID=1, Address=0x0000, Size=100 bytes
```


#### **Free Memory**
```
free <block_id>
```

**Parameters:**
- `block_id`: ID returned from malloc

**Examples:**
```
> free 1              # Free block ID 1
> free 3              # Free block ID 3
```

**Output:**
```
Freed: Block ID=1 (100 bytes)
```

---

#### **Set Alignment**
```
align <bytes>
```

**Parameters:**
- `bytes`: Alignment value (must be power of 2: 1, 2, 4, 8, 16, 32, ...)

**Examples:**
```
> align 1             # No alignment (exact fit)
> align 8             # 8-byte alignment
> align 16            # 16-byte alignment
```

#### **Visualize Memory**
```
dump
```

**Output:**
```
========================================
         MEMORY VISUALIZATION
========================================

ALLOCATED BLOCKS:
  Block ID=1: [0x0000-0x0063] (100 bytes)
  Block ID=2: [0x0064-0x012b] (200 bytes)

FREE BLOCKS:
  [0x012c-0x03ff] (724 bytes)

FRAGMENTATION SUMMARY:
  Internal:  0.00%
  External:  0.00% 
```

---

#### **View Statistics**
```
stats
```

**Output:**
```
========================================
     MEMORY STATISTICS
========================================
Total Memory:        1024 bytes
Used Memory:          300 bytes
Free Memory:          724 bytes
Memory Utilization:   29.30%

Block Count:
  Allocated Blocks:  2
  Free Blocks:       1
  Total Blocks:      3

Allocation Statistics:
  Total Allocations:     2
  Total Deallocations:   0
  Failed Allocations:    0
  Success Rate:        100.00%

Fragmentation:
  Internal:   0.00% 
  External:   0.00% 
```

---

### 3.2 Complete Example Session
```
> init 1024 first
Memory initialized: 1024 bytes
Strategy: First Fit

> malloc 100
Allocated: Block ID=1, Address=0x0000, Size=100 bytes

> malloc 200
Allocated: Block ID=2, Address=0x0064, Size=200 bytes

> malloc 150
Allocated: Block ID=3, Address=0x012c, Size=150 bytes

> dump
========================================
         MEMORY VISUALIZATION
========================================

ALLOCATED BLOCKS:
  Block ID=1: [0x0000-0x0063] (100 bytes)
  Block ID=2: [0x0064-0x012b] (200 bytes)
  Block ID=3: [0x012c-0x01bb] (150 bytes)

FREE BLOCKS:
  [0x01bc-0x03ff] (574 bytes)

> free 2
Freed: Block ID=2 (200 bytes)

> dump
========================================
         MEMORY VISUALIZATION
========================================

ALLOCATED BLOCKS:
  Block ID=1: [0x0000-0x0063] (100 bytes)
  Block ID=3: [0x012c-0x01bb] (150 bytes)

FREE BLOCKS:
  [0x0064-0x012b] (200 bytes)  
  [0x01bc-0x03ff] (574 bytes)

FRAGMENTATION SUMMARY:
  External:  25.81% 

> free 1
Freed: Block ID=1 (100 bytes)

> dump
[0x0000-0x012b] FREE [300 bytes]
[0x012c-0x01bb] USED (ID= 3) [150 bytes]
[0x01bc-0x03ff] FREE [574 bytes]

> free 3
Freed: Block ID=3 (150 bytes)

> dump
[0x0000-0x03ff] FREE [1024 bytes]  

> stats
Total Allocations:     3
Total Deallocations:   3
Memory Utilization:   0.00% 
Fragmentation:        0.00%

> exit
Goodbye!
```

---

## 4. Cache Simulator Guide

### 4.1 Basic Commands

#### **Initialize Cache**
```
init
```

**Creates default 3-level hierarchy:**
- L1: 32 KB
- L2: 256 KB
- L3: 8 MB

**Output:**
```
L1 Cache initialized: 32768 bytes, 64 byte blocks, direct-mapped
L2 Cache initialized: 262144 bytes, 64 byte blocks, direct-mapped
L3 Cache initialized: 8388608 bytes, 64 byte blocks, direct-mapped
3-level direct-mapped cache hierarchy initialized
```

---

#### **Custom Cache Sizes**
```
custom <L1_KB> <L2_KB> <L3_KB>
```

**Parameters:**
- `L1_KB`: L1 size in kilobytes
- `L2_KB`: L2 size in kilobytes
- `L3_KB`: L3 size in kilobytes

**Examples:**
```
> custom 64 512 16384    # Larger cache
> custom 16 128 4096     # Smaller cache
```

---

#### **Set Replacement Policy**
```
policy <fifo|lru|lfu>
```

**Examples:**
```
> policy fifo            # First-In-First-Out
> policy lru             # Least Recently Used
> policy lfu             # Least Frequently Used
```

**Note:** Policy applies after reinitialization.

---

#### **Access Single Address**
```
access <address>
```

**Parameters:**
- `address`: Memory address (decimal or hex)

**Examples:**
```
> access 0               # Access address 0
> access 1000            # Access address 1000
> access 0x100           # Access address 256 (hex)
```

**Output:**
```
Access 0x0 → MISS       # First access (cold cache)
Access 0x0 → HIT        # Second access (cached)
```

---

#### **Sequential Read**
```
read <start> <count>
```

**Parameters:**
- `start`: Starting address
- `count`: Number of accesses

**Examples:**
```
> read 0 100             # Read 100 consecutive addresses
> read 1000 50           # Read 50 addresses starting at 1000
```

**Output:**
```
Sequential read from 0x0 for 100 accesses:
  Hits: 98/100 (98.00%)
```

---

#### **Random Access**
```
random <count>
```

**Parameters:**
- `count`: Number of random accesses

**Examples:**
```
> random 1000            # 1000 random accesses
> random 500             # 500 random accesses
```

**Output:**
```
Random access pattern (1000 accesses):
  Hits: 287/1000 (28.70%)
```

---

#### **Write to Address**
```
write <address> <data>
```

**Parameters:**
- `address`: Memory address
- `data`: Value to write

**Examples:**
```
> write 1000 42          # Write 42 to address 1000
> write 0 255            # Write 255 to address 0
```

---

#### **View Configuration**
```
config
```

**Output:**
```
========================================
       CACHE HIERARCHY CONFIG
========================================

L1 Cache Configuration:
  Size:          32768 bytes
  Block size:    64 bytes
  Associativity: Direct-mapped 
  Total lines:   512
  Modified bit:  Supported
  Policy:        FIFO

[L2 and L3 configurations...]
```

---

#### **View Statistics**
```
stats
```

**Output:**
```
========================================
     CACHE HIERARCHY STATISTICS
========================================
  L1 Cache:
    Hits:            98
    Misses:          2
    Accesses:      100
    Hit Rate:    98.00%

  L2 Cache:
    Hits:            0
    Misses:          2
    Accesses:        2
    Hit Rate:     0.00%

  L3 Cache:
    Hits:            0
    Misses:          2
    Accesses:        2
    Hit Rate:     0.00%

  Memory Accesses: 2
========================================
```

---

#### **Reset Statistics**
```
reset
```

**Clears all counters and cache contents.**

**Output:**
```
Statistics reset
```

---

### 4.2 Complete Example Session
```
> init
3-level cache hierarchy initialized

> config
[Shows L1, L2, L3 configuration]

> reset
Statistics reset

> access 100
Access 0x64 MISS     

> access 100
Access 0x64 HIT      

> access 100
Access 0x64 HIT

> stats
L1 Cache:
  Hits:     2
  Misses:   1
  Hit Rate: 66.67%     

> reset
Statistics reset

> read 0 100
Sequential read from 0x0 for 100 accesses:
  Hits: 98/100 (98.00%)

> stats
L1 Cache:
  Hits:     98
  Misses:   2
  Hit Rate: 98.00%     

> reset
Statistics reset

> random 1000
Random access pattern (1000 accesses):
  Hits: 287/1000 (28.70%)

> stats
L1 Cache:
  Hits:     287
  Misses:   713
  Hit Rate: 28.70%     

> exit
Goodbye!
```

---

## 5. Common Use Cases

### 5.1 Comparing Allocation Strategies
```bash
# Test First Fit
init 1024 first
malloc 100
malloc 100
malloc 150
malloc 150
malloc 150
free 2
free 4
dump
malloc 100
dump
stats

# Test Best Fit
init 1024 best 
malloc 100
malloc 200
malloc 150
malloc 150
malloc 200
free 2
free 4
dump
malloc 100
dump
stats

# Test Worst Fit
init 1024 worst
malloc 100
malloc 100
malloc 150
malloc 150
malloc 150
free 2
free 4
dump
malloc 100
dump 
stats

# Compare where the 50 bytes went in each case
```

---

### 5.2 Demonstrating Fragmentation

**Internal Fragmentation:**
```bash
init 1024 first
align 16           
malloc 100         
malloc 150        
stats
```

**External Fragmentation:**
```bash
init 1000 first
malloc 100
malloc 100
malloc 100
malloc 100
free 2             
free 4             
dump               
stats              
```

---

### 5.3 Testing Cache Locality

**Temporal Locality (good):**
```bash
init
reset
access 1000
access 1000
access 1000
stats              
```

**Spatial Locality (excellent):**
```bash
init
reset
read 0 100         # Sequential access
stats              # Expect 95%+ hit rate
```

**Poor Locality (bad):**
```bash
init
reset
random 1000        # Random access
stats              # Expect 25-40% hit rate
```

---

### 5.4 Demonstrating Cache Conflicts
```bash
init
reset
access 0
access 32768       # Conflicts with 0
access 0
access 32768
stats              # Expect 0% hit rate (all misses)
```

**Why?** Both addresses map to the same cache line in direct-mapped cache.

---

## 6. Tips and Best Practices

### 6.1 Memory Allocator Tips

✅ **DO:**
- Note block IDs when allocating (needed for freeing)
- Use `dump` frequently to visualize memory
- Test with different strategies to see differences
- Use alignment to demonstrate internal fragmentation
- Create fragmentation scenarios to understand impact

❌ **DON'T:**
- Try to free a block twice
- Use invalid block IDs
- Expect memory to grow after initialization
- Use alignment values that aren't powers of 2

---

### 6.2 Cache Simulator Tips

✅ **DO:**
- Reset statistics between tests for clarity
- Use `read` for sequential patterns
- Use `random` for poor locality demonstration
- Compare policies with same workload
- Understand that first access is always a miss

❌ **DON'T:**
- Forget to initialize cache before accessing
- Expect set-associative behavior (it's direct-mapped)
- Compare policies without resetting between tests
- Ignore the impact of 64-byte blocks on spatial locality

---

## 7. Command Quick Reference

### Memory Allocator

| Command | Syntax | Example |
|---------|--------|---------|
| Initialize | `init <size> <strategy>` | `init 1024 first` |
| Allocate | `malloc <size>` | `malloc 100` |
| Free | `free <id>` | `free 1` |
| Set Alignment | `align <bytes>` | `align 16` |
| Visualize | `dump` | `dump` |
| Statistics | `stats` | `stats` |
| Help | `help` | `help` |
| Exit | `exit` | `exit` |

---

### Cache Simulator

| Command | Syntax | Example |
|---------|--------|---------|
| Initialize | `init` | `init` |
| Custom | `custom <L1> <L2> <L3>` | `custom 32 256 8192` |
| Set Policy | `policy <fifo\|lru\|lfu>` | `policy lru` |
| Access | `access <addr>` | `access 1000` |
| Sequential Read | `read <start> <count>` | `read 0 100` |
| Random Access | `random <count>` | `random 1000` |
| Write | `write <addr> <data>` | `write 1000 42` |
| Config | `config` | `config` |
| Statistics | `stats` | `stats` |
| Reset | `reset` | `reset` |
| Help | `help` | `help` |
| Exit | `exit` | `exit` |

---

**Happy Simulating!** 