<div align="center">

# Memory Management Simulator

</div>

## 📖 Overview

The **Memory Management Simulator** is a powerful tool designed to demonstrate fundamental operating system concepts including:

- 🎯 **Dynamic Memory Allocation** - First Fit, Best Fit, and Worst Fit strategies
- 🧩 **Fragmentation Analysis** - Track and visualize internal and external fragmentation
- ⚡ **Cache Simulation** - 3-level cache hierarchy with multiple replacement policies
- 📊 **Performance Metrics** - Comprehensive statistics and visualization

Perfect for anyone curious about how computers manage memory!

---

## ✨ Features

### Memory Allocator

- ✅ **Three Allocation Strategies**
  - First Fit - Fast allocation, uses first available block
  - Best Fit - Minimal waste, finds smallest suitable block
  - Worst Fit - Reduces fragmentation, uses largest block

- ✅ **Advanced Features**
  - Dynamic block splitting and coalescing
  - Configurable memory alignment (1, 8, 16, 32 bytes)
  - Real-time fragmentation tracking
  - Visual memory state display

- ✅ **Comprehensive Statistics**
  - Memory utilization percentage
  - Internal fragmentation tracking
  - External fragmentation analysis
  - Success/failure rates

### Cache Simulator

- ✅ **Realistic Cache Hierarchy**
  - L1 Cache: 32 KB (512 lines)
  - L2 Cache: 256 KB (4096 lines)
  - L3 Cache: 8 MB (131,072 lines)
  - Direct-mapped organization

- ✅ **Multiple Replacement Policies**
  - FIFO (First-In, First-Out)
  - LRU (Least Recently Used)
  - LFU (Least Frequently Used)

- ✅ **Performance Analysis**
  - Hit/Miss statistics per level
  - Hit rate calculations
  - Miss penalty propagation
  - Temporal and spatial locality demonstration

---

## 🎥 Demo Video

🎬 **Watch the full demonstration:**

> 📎 **[Google Drive Link](https://drive.google.com/drive/u/3/folders/1qtA89gKyztHcNwRJFvTTOQs-JvsqqU-D)** - Complete walkthrough of all features

**Link:** https://drive.google.com/drive/u/3/folders/1qtA89gKyztHcNwRJFvTTOQs-JvsqqU-D

---

## 🚀 Quick Start

### Prerequisites

- **Compiler:** GCC 7.0+ or MinGW-w64
- **Build Tool:** GNU Make
- **Platform:** Windows 10+ or Linux (Ubuntu 20.04+)

### Installation
```bash
# Clone the repository
git clone https://github.com/sourav-101/Memory_Management_Simulator
cd Memory_Management_Simulator

# Build the project
make clean
make

# Run memory allocator
./bin/memsim.exe

# Run cache simulator
./bin/cachesim.exe
```

---

## 💻 Usage

### Memory Allocator
```bash
> init 1024 first          # Initialize 1KB memory with First Fit
> malloc 100               # Allocate 100 bytes
> malloc 200               # Allocate 200 bytes
> dump                     # Visualize memory layout
> stats                    # Show statistics
> free 1                   # Free block ID 1
> exit                     # Exit simulator
```

**Example Output:**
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

### Cache Simulator
```bash
> init                    # Initialize 3-level cache
> access 0                # Access address 0
> read 0 100              # Sequential access (100 addresses)
> random 1000             # Random access (1000 accesses)
> stats                   # Show hit/miss statistics
> exit                    # Exit simulator
```

**Example Output:**
```
========================================
     CACHE HIERARCHY STATISTICS
========================================
  L1 Cache:
    Hits:            98
    Misses:          2
    Accesses:        100
    Hit Rate:        98.00%

  L2 Cache:
    Hits:            0
    Misses:          2
    Hit Rate:        0.00%
```

---

## 📚 Documentation

Comprehensive documentation is available in the `docs/` folder:

| Document | Description |
|----------|-------------|
| **[Design Document](docs/1_design.md)** | Architecture, algorithms, and data structures |
| **[Build Instructions](docs/2_build_instructions.md)** | Compilation and setup guide |
| **[Test Report](docs/3_test_report.md)** | Test cases and validation results |
| **[User Manual](docs/4_user_manual.md)** | Complete command reference and examples |

---

## 🧪 Testing

Run comprehensive test suite:
```bash
cd test_artifacts/test_scripts
./run_all_tests.bat       # Windows
./run_all_tests.sh        # Linux
```

**Test Coverage:**
- ✅ 5 Memory Allocator workloads
- ✅ 5 Cache Simulator workloads
- ✅ 100% feature coverage
- ✅ Edge cases and error handling

---

## 📊 Project Structure
```
Memory_Management_Simulator/
├── src/                   # Source code
│   ├── main.cpp           # Memory allocator CLI
│   ├── cache_main.cpp     # Cache simulator CLI
│   ├── allocator/         # Allocation algorithms
│   ├── cache/             # Cache simulation
│   └── common/            # Shared types
├── include/               # Header files
│   ├── allocator/         
│   ├── cache/             
│   └── common/            
├── docs/                  # Complete documentation
│   ├── test_artifacts/    # Test workloads and results
│   ├── 1_design.md
│   ├── 2_build_instructions.md
│   ├── 3_test_report.md
│   ├── 4_user_manual.md
├── bin/                   # Compiled executables
└── Makefile               # Build configuration
```

---

## 🎓 Educational Value

This simulator teaches:

1. **Memory Allocation Strategies**
   - Trade-offs between speed and space efficiency
   - Impact of allocation strategy on fragmentation

2. **Fragmentation Analysis**
   - Internal vs external fragmentation
   - How alignment affects memory waste

3. **Cache Behavior**
   - Hit rate impact on performance (50× speedup!)
   - Temporal and spatial locality principles
   - Cache hierarchy benefits

4. **Performance Optimization**
   - Why sequential access is faster (98% hit rate)
   - Cache conflicts in direct-mapped caches
   - Replacement policy comparison

---

## 🔬 Key Demonstrations

### Allocation Strategy Comparison

| Strategy | Speed | Space Efficiency | Best For |
|----------|-------|------------------|----------|
| **First Fit** | ⚡ Fast | Medium | General purpose |
| **Best Fit** | 🐌 Slow | High | Space-critical |
| **Worst Fit** | 🐌 Slow | Medium | Similar-sized allocations |

### Cache Performance Impact

| Access Pattern | Hit Rate | Performance |
|----------------|----------|-------------|
| **Sequential** | 98% | ⚡⚡⚡ Excellent |
| **Temporal** | 80% | ⚡⚡ Good |
| **Random** | 30% | 🐌 Poor |
| **Conflicting** | 0% | 💥 Worst |

---

## 🛠️ Technical Details

### Memory Allocator

- **Algorithm Complexity:** O(n) for allocation
- **Memory Model:** Contiguous byte-addressable
- **Block Management:** Dynamic splitting and coalescing
- **Alignment Support:** Powers of 2 (1, 2, 4, 8, 16, 32, 64)

### Cache Simulator

- **Address Space:** 32-bit
- **Block Size:** 64 bytes (industry standard)
- **Organization:** Direct-mapped
- **Policies:** FIFO, LRU, LFU
- **Statistics:** Per-level hit/miss tracking

---

## 👨‍💻 Author

- Name: **Sourav Gupta**

- Email: quantumdynamo676@gmail.com
---
