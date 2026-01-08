# Memory Management Simulator

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Memory Layout and Assumptions](#2-memory-layout-and-assumptions)
3. [Allocation Strategy Implementations](#3-allocation-strategy-implementations)
4. [Cache Hierarchy and Replacement Policy](#4-cache-hierarchy-and-replacement-policy)
5. [Data Structures](#5-data-structures)
6. [Algorithms and Implementation](#6-algorithms-and-implementation)
7. [Limitations](#7-limitations)

--- 


## 1. Project Overview

### 1.1 Purpose

This project implements a memory management simulator to demonstrate fundamental operating system concepts including:
- Dynamic memory allocation strategies 
- Block management 
- Fragmentation Analysis
- Multilevel cache hierarchy simulation
- Cache replacement policies

### 1.2 Scope

**Memory Allocator:**
- Physical memory simulation with configurable size
- Three allocation strategies: First Fit, Best Fit, Worst Fit
- Dynamic block splitting and coalescing
- Internal fragmentation tracking (with alignment support)
- External fragmentation tracking
- Comprehensive statistics and visualization

**Cache Simulator:**
- 3-level cache hierarchy (L1, L2, L3)
- Direct-mapped cache organization
- Configurable cache sizes and block sizes
- Three replacement policies: FIFO, LRU, LFU
- Hit/miss statistics per level
- Miss penalty propagation tracking

### 1.3 Technology Stack

- **Language:** C++ (C++11 standard)
- **Compiler:** g++ (MinGW/GCC)
- **Build System:** GNU Make
- **Platform:** Cross-platform (Windows/Linux)
- **Development Environment:** Windows with MSYS2

---

## 2. Memory Layout and Assumptions

### 2.1 Physical Memory Model

The simulator represents physical memory as a contiguous block of bytes that is dynamically divided into variable-sized blocks based on allocation requests.

#### **Memory Organization Diagram:**
```
┌──────────────────────────────────────────────────────────────┐
│                  Total Memory (Eg-1024 bytes)                │
│  ┌──────────────┬──────────────┬──────────────┬───────────┐  │
│  │   Block 1    │   Block 2    │   Block 3    │ Block 4   │  │
│  │   USED       │   FREE       │   USED       │  FREE     │  │ 
│  │  (ID=1)      │              │  (ID=3)      │           │  │
│  │  100 bytes   │  200 bytes   │  150 bytes   │ 574 bytes │  │
│  └──────────────┴──────────────┴──────────────┴───────────┘  │ 
│  ↑              ↑              ↑              ↑           ↑  │
│  0x0000      0x0064         0x012C        0x01C8      0x03FF │
└──────────────────────────────────────────────────────────────┘

Each block stores:
- Start address 
- Size in bytes
- Status (free/used) 
- Block ID (unique identifier)
```

### 2.2 Memory Assumptions

| Assumption | Value/Description | 
|------------|-------------------|
| **Memory Unit** | Bytes | 
| **Address Space** | 32-bit addresses | 
| **Initial State** | Single large free block | 
| **Minimum Allocation** | 1 byte | 
| **Maximum Allocation** | Total available memory | 
| **Block Organization** | Contiguous, ordered by address | 
| **Alignment** | Configurable (1, 8, 16, 32 bytes) | 

---

## 3. Allocation Strategy Implementations

### 3.1 First Fit Strategy

#### **Algorithm:**
Search memory from beginning and allocate the **first** block that is big enough.

```
First_Fit(requested_size)
1. FOR each block IN blocks DO
2.     IF block.is_free AND block.size >= requested_size THEN
3.         ALLOCATE from this block
4.         RETURN success
5.     END IF
6. END FOR
7. RETURN failure (no suitable block)
```

#### **Characteristics:**

| Aspect | Description |
|--------|-------------|
| **Time Complexity** | O(n) |
| **Space Complexity** | O(1) |
| **Advantages** | Fast<br>Simple to implement<br>Good for sequential allocations |
| **Disadvantages** | Can fragment start of memory<br>May leave large gaps at end unused |

#### **Example Execution:**
```
Initial Memory:
[FREE 1000 bytes]

malloc(100):
[USED 100][FREE 900]  ← Allocates from first (and only) free block

malloc(200):
[USED 100][USED 200][FREE 700]  ← Again, first available

free(100):
[FREE 100][USED 200][FREE 700]  ← Block 1 freed

malloc(50):
[USED 50][FREE 50][USED 200][FREE 700]  ← Uses FIRST free block
```

---

### 3.2 Best Fit Strategy

#### **Algorithm:**
Search **entire memory** and allocate the **smallest** block big enough.
```
Best_Fit(requested_size)
1. best_block = null
2. best_size = INFINITY
3. FOR each block IN blocks DO
4.     IF block.is_free AND block.size >= requested_size THEN
5.         IF block.size < best_size THEN
6.             best_block = block
7.             best_size = block.size
8.         END IF
9.     END IF
10. END FOR
11. IF best_block found THEN ALLOCATE
12. ELSE RETURN failure
```

#### **Characteristics:**

| Aspect | Description |
|--------|-------------|
| **Time Complexity** | O(n) |
| **Space Complexity** | O(1) |
| **Advantages** | Minimizes wasted space<br>Better space utilization<br>Leaves larger blocks intact |
| **Disadvantages** | Slower<br>Creates many small unusable fragments |

#### **Example Execution:**
```
Memory State:
[USED][FREE 300][USED][FREE 100][USED][FREE 500]

malloc(90):
Candidates: 300, 100, 500
Best fit: 100 (smallest that fits)

Result:
[USED][FREE 300][USED][USED 90][FREE 10][USED][FREE 500]
```

---

### 3.3 Worst Fit Strategy

#### **Algorithm:**
Search entire memory and allocate the **largest** free block.
```
Worst_Fit(requested_size)
1. worst_block = null
2. worst_size = 0
3. FOR each block IN blocks DO
4.     IF block.is_free AND block.size >= requested_size THEN
5.         IF block.size > worst_size THEN
6.             worst_block = block
7.             worst_size = block.size
8.         END IF
9.     END IF
10. END FOR
11. IF worst_block found THEN ALLOCATE
12. ELSE RETURN failure
```

#### **Characteristics:**

| Aspect | Description |
|--------|-------------|
| **Time Complexity** | O(n) |
| **Space Complexity** | O(1) |
| **Advantages** | Leaves larger remaining fragments<br>Remaining space more likely usable<br>Good when allocations similar size |
| **Disadvantages** | Quickly fragments large blocks<br>Can exhaust large blocks<br>Poor for mixed sizes |

#### **Example Execution:**
```
Memory State:
[USED][FREE 300][USED][FREE 100][USED][FREE 500]

malloc(90):
Candidates: 300, 100, 500
Worst fit: 500 (largest)

Result:
[USED][FREE 300][USED][FREE 100][USED][USED 90][FREE 410]
```

---

### 3.4 Strategy Comparison

| Strategy | Speed | Space Efficiency | Fragmentation | Best Use Case |
|----------|-------|-----------------|---------------|---------------|
| **First Fit** | Fast | Medium | High | General purpose, fast allocation needed |
| **Best Fit** | Slow | High | High | Space-critical, varying sizes |
| **Worst Fit** | Slow | Medium | Medium | Similar-sized allocations |

---

### 3.5 Block Splitting

When an allocated block is larger than the request, split it into two blocks.

#### **Algorithm:**
```
Split_Block(block_index, allocated_size)
1. original_block = blocks[block_index]
2. IF original_block.size == allocated_size THEN
3.     RETURN (exact fit, no split needed)
4. END IF
5. 
6. leftover_start = original_block.start_address + allocated_size
7. leftover_size = original_block.size - allocated_size
8. 
9. CREATE new_block(leftover_start, leftover_size, FREE)
10. UPDATE original_block.size = allocated_size
11. INSERT new_block AFTER original_block
```

#### **Visual Example:**
```
Before Split:
┌─────────────────────────┐
│    FREE 500 bytes       │
│    Address: 0x0100      │
└─────────────────────────┘

malloc(200):

After Split:
┌─────────────────┬──────────────────┐
│ USED 200 bytes  │ FREE 300 bytes   │
│ Address: 0x0100 │ Address: 0x01C8  │
└─────────────────┴──────────────────┘
```

#### **Implementation Details:**
```cpp
void MemoryAllocator::split_block(int block_index, Size size) {
    MemoryBlock& block = blocks[block_index];
    
    if (block.size == size) 
        return;  
    
    Address leftover_start = block.start_address + size;
    Size leftover_size = block.size - size;
    
    // Create leftover block
    MemoryBlock leftover(leftover_start, leftover_size, true, -1, 0);
    
    // Update current block size
    block.size = size;
    
    // Insert leftover into block list
    blocks.insert(blocks.begin() + block_index + 1, leftover);
}
```

---

### 3.6 Block Coalescing

Merge adjacent free blocks to reduce external fragmentation.

#### **Algorithm:**
```
Coalesce_Blocks()
1. merged = true
2. WHILE merged DO
3.     merged = false
4.     FOR i = 0 TO blocks.size - 2 DO
5.         IF blocks[i].is_free AND blocks[i+1].is_free THEN
6.             blocks[i].size += blocks[i+1].size
7.             REMOVE blocks[i+1]
8.             merged = true
9.             BREAK
10.        END IF
11.    END FOR
12. END WHILE
```

#### **Visual Example:**
```
Before Coalescing:
┌──────┬──────┬──────┬──────┐
│ USED │ FREE │ FREE │ USED │
│ 100  │ 150  │ 200  │ 100  │
└──────┴──────┴──────┴──────┘

After Coalescing:
┌──────┬─────────────┬──────┐
│ USED │    FREE     │ USED │
│ 100  │    350      │ 100  │
└──────┴─────────────┴──────┘
```

#### **Why Coalescing Matters:**

**Without Coalescing:**
```
Memory: [USED][FREE 50][FREE 50][FREE 50][USED]
Request: 100 bytes
Result: FAIL (no single block ≥ 100)
```

**With Coalescing:**
```
Memory: [USED][FREE 50][FREE 50][FREE 50][USED]
Coalesce: [USED][FREE 150][USED]
Request: 100 bytes
Result: SUCCESS 
```

#### **Implementation:**
```cpp
void MemoryAllocator::coalesce_blocks() {
    bool merged = true;
    
    while (merged) {
        merged = false;
        
        for (size_t i = 0; i < blocks.size() - 1; i++) {
            if (blocks[i].is_free && blocks[i+1].is_free) {
                // Merge blocks
                blocks[i].size += blocks[i+1].size;
                
                // Remove the second block
                blocks.erase(blocks.begin() + i + 1);
                
                merged = true;
                break; 
            }
        }
    }
}
```

**Time Complexity:** O(n²) in worst case 

---

### 3.7 Alignment Support

#### **What is Alignment?**

Alignment forces allocations to start at addresses that are multiples of a specified value.

**Example:**
```
16-byte alignment:
- Request 100 bytes
- Round up to next multiple of 16: 112 bytes
- Waste: 12 bytes (internal fragmentation)
```

#### **Why Alignment Matters:**

1. **CPU Performance:** Aligned data is faster to access
2. **Hardware Requirements:** Some architectures require alignment
3. **SIMD Operations:** SSE/AVX need 16/32-byte alignment

#### **Implementation:**
```cpp
Size aligned_size = requested_size;
if (alignment > 1) {
    aligned_size = ((requested_size+alignment-1)/alignment)*alignment;
}
```

#### **Example Calculations:**

| Requested | Alignment | Allocated | Waste |
|-----------|-----------|-----------|-------|
| 100 | 1 (none) | 100 | 0 |
| 100 | 8 | 104 | 4 |
| 100 | 16 | 112 | 12 |
| 100 | 32 | 128 | 28 |
| 150 | 16 | 160 | 10 |

---

### 3.8 Fragmentation Tracking

#### **Internal Fragmentation:**

**Definition:** Wasted space **within** allocated blocks.

**Formula:**
```
Internal_Frag = (Allocated_Size - Requested_Size) / Allocated_Size × 100%
```

**Example:**
```
Request: 100 bytes
Allocated: 112 bytes (16-byte alignment)
Internal Frag: 12 / 112 = 10.71%
```

---

#### **External Fragmentation:**

**Definition:** Wasted space **between** allocated blocks (unusable free space).

**Formula:**
```
External_Frag = (Total_Free - Largest_Free) / Total_Free × 100%
```

**Example:**
```
Free blocks: 100, 50, 50 (total = 200)
Largest: 100
External Frag: 100 / 200 = 50%

Cannot allocate 150 bytes despite having 200 free!
```

---

## 4. Cache Hierarchy and Replacement Policy

### 4.1 Cache Hierarchy Overview

This simulator implements a realistic 3-level cache hierarchy modeling modern CPU architectures.

#### **Hierarchy Structure:**
```
┌────────────────────────────────┐
│            CPU Core            │
└───────────────┬────────────────┘
                │
                ▼
    ┌───────────────────────┐
    │        L1 Cache       │   ← Smallest, Fastest
    │         32 KB         │     1-2 cycles (~0.5 ns)
    │    512 lines × 64B    │     On-chip
    │     Direct-mapped     │
    └───────────┬───────────┘
                │ MISS (10%)
                ▼
    ┌───────────────────────┐
    │        L2 Cache       │   ← Medium
    │         256 KB        │     10-20 cycles (~5 ns)
    │    4096 lines × 64B   │     On-chip
    │     Direct-mapped     │
    └───────────┬───────────┘
                │ MISS (20%)
                ▼
    ┌───────────────────────┐
    │        L3 Cache       │   ← Larger, Slower
    │          8 MB         │     40-75 cycles (~20 ns)
    │   131072 lines × 64B  │     Shared between cores
    │     Direct-mapped     │
    └───────────┬───────────┘
                │ MISS (30%)
                ▼
    ┌───────────────────────┐
    │   Main Memory (RAM)   │   ← Largest, Slowest
    │        8-16 GB        │     200+ cycles (~100 ns)
    │         DRAM          │
    └───────────────────────┘

Speed Comparison:
L1:     1× (baseline)
L2:     10× slower than L1
L3:     40× slower than L1
Memory: 200× slower than L1
```

---

### 4.2 Cache Configuration

#### **Detailed Specifications:**

| Parameter | L1 | L2 | L3 | Justification |
|-----------|----|----|-----|---------------|
| **Size** | 32 KB | 256 KB | 8 MB | Industry standard progression |
| **Block Size** | 64 bytes | 64 bytes | 64 bytes | Standard across all levels |
| **Total Lines** | 512 | 4,096 | 131,072 | Size / Block_size |
| **Associativity** | 1-way  | 1-way | 1-way | Simplicity for education |
| **Policy** | FIFO/LRU/LFU | FIFO/LRU/LFU | FIFO/LRU/LFU | User-selectable |
| **Access Time** | 1 cycle | 10 cycles | 40 cycles | Realistic latencies |

#### **Why These Values?**

**Block Size = 64 bytes:**
- Intel/AMD/ARM standard
- Balances spatial locality vs overhead
- Matches memory bus width

**Direct-Mapped:**
- Educational value (shows conflicts clearly)
- Fast O(1) lookup
- Simple implementation
- Real systems use this for L1

**Size Ratios:**
- L2 = 8× L1 (captures L1 evictions)
- L3 = 32× L2 (large working sets)
- Standard in modern CPUs

---

### 4.3 Address Decomposition

Addresses are divided into three fields to locate data in cache:
```
32-bit Address Structure:

┌──────────────────┬────────────────┬──────────────┐
│       Tag        │     Index      │    Offset    │
│    17 bits       │    9 bits      │    6 bits    │
└──────────────────┴────────────────┴──────────────┘
       │                  │                │
       │                  │                └─── Which byte within block (0-63)
       │                  └──────────────────── Which cache line (0-511 for L1)
       └─────────────────────────────────────── Unique block identifier
```

#### **Bit Field Calculations:**

For L1 (32 KB, 64-byte blocks, 512 lines):
```
Offset bits = log₂(Block_size)
            = log₂(64)
            = 6 bits

Index bits = log₂(Number_of_lines)
           = log₂(512)
           = 9 bits

Tag bits = 32 - Offset_bits - Index_bits
         = 32 - 6 - 9
         = 17 bits
```

#### **Example: Address 0x12345 (74565₁₀)**
```
Binary: 0001 0010 0011 0100 0101

Breakdown:
Tag:    0 0010 0100 0110 100  (17 bits)  = 0x1234
Index:  0 0101                 (9 bits)  = 5
Offset: 000101                 (6 bits)  = 5

Result:
- Maps to cache line #5
- Byte offset 5 within that line
- Tag 0x1234 for matching
```

#### **Why This Matters:**

**Same Index = Same Cache Line:**
```
Address 0:      Index = 0 → Line 0
Address 32768:  Index = 0 → Line 0  (CONFLICT!)
```

Both addresses map to line 0, causing evictions.

---

### 4.4 Cache Line Structure

Each cache line stores:
```cpp
struct CacheLine {
    bool valid;              // Is this line holding valid data?
    uint32_t tag;            // Tag for address matching
    uint32_t data;           // Cached data (simplified)
    bool modified;           // Dirty bit (has data been written?)
    
    int timestamp;           // LRU: Last access time
    int access_count;        // LFU: Number of accesses
    int insertion_order;     // FIFO: When was it inserted?
};
```

---

### 4.5 Cache Access Flow

#### **Step-by-Step Process:**
```
1. CPU requests address X
   │
   ▼
2. Decompose address
   ├─ Extract TAG
   ├─ Extract INDEX
   └─ Extract OFFSET
   │
   ▼
3. Access cache line[INDEX]
   │
   ▼
4. Check: line.valid AND line.tag == TAG?
   │
   ├─ YES → CACHE HIT 
   │  ├─ Update metadata (LRU/LFU/FIFO)
   │  └─ Return data to CPU
   │
   └─ NO → CACHE MISS 
      ├─ Propagate to next level (L2/L3/Memory)
      ├─ Wait for data
      ├─ Bring data into this cache
      │  ├─ Set line.valid = true
      │  ├─ Set line.tag = TAG
      │  ├─ Set line.data = fetched_data
      │  └─ Update metadata
      └─ Return data to CPU
```

#### **Flowchart:**
```
         ┌───────────────────┐
         │  Access Address   │
         └─────────┬─────────┘
                   │
                   ▼
         ┌───────────────────┐
         │ Decompose Address │
         │ TAG│INDEX│OFFSET  │
         └─────────┬─────────┘
                   │
                   ▼
         ┌───────────────────┐
         │ Check line[INDEX] │
         └─────────┬─────────┘
                   │
         ┌─────────┴─────────┐
         │                   │
      Valid?             Invalid
      Tag Match?           or
         │              Tag Mismatch
         │                   │
         ▼                   ▼
    ┌────────┐         ┌─────────┐
    │  HIT!  │         │  MISS!  │
    └───┬────┘         └────┬────┘
        │                   │
        │                   ▼
        │           ┌───────────────┐
        │           │ Fetch from    │
        │           │ Next Level    │
        │           └───────┬───────┘
        │                   │
        │                   ▼
        │           ┌───────────────┐
        │           │ Replace Line  │
        │           │ Update Cache  │
        │           └───────┬───────┘
        │                   │
        └───────────────────┴──────►
                    │
                    ▼
            ┌───────────────┐
            │ Return Data   │
            │ to CPU        │
            └───────────────┘
```

---

### 4.6 Replacement Policies

When a cache miss occurs and the cache line is already occupied, we need to decide which data to evict.

---

#### **4.6.1 FIFO (First-In, First-Out)**

**Concept:** Evict the oldest cache entry (based on insertion time).

**Metadata Used:**
```cpp
int insertion_order;  
```

**Algorithm:**
```
ON MISS:
1. Find line with lowest insertion_order
2. Evict that line
3. Insert new data
4. Set insertion_order = ++global_counter
```

**Example:**
```
Cache State:
Line A: insertion_order = 1 (oldest)
Line B: insertion_order = 5
Line C: insertion_order = 3

New access (miss) → Evict Line A (lowest = 1)
```

**Characteristics:**
- Simple to implement
- Fair (oldest goes first)
- Doesn't consider usage patterns
- May evict frequently used data

**Best For:** Simple systems, predictable access patterns

---

#### **4.6.2 LRU (Least Recently Used)**

**Concept:** Evict the entry that hasn't been accessed for the longest time.

**Metadata Used:**
```cpp
int timestamp; 
```

**Algorithm:**
```
ON ACCESS (hit or miss):
1. Set line.timestamp = ++global_time

ON MISS:
1. Find line with lowest timestamp
2. Evict that line
3. Insert new data
4. Set timestamp = ++global_time
```

**Example:**
```
Cache State (current_time = 10):
Line A: timestamp = 3 (oldest access)
Line B: timestamp = 9
Line C: timestamp = 7

New access (miss) → Evict Line A (lowest = 3)

After:
Line A: timestamp = 11 (new data)
Line B: timestamp = 9
Line C: timestamp = 7
```

**Characteristics:**
- Good for temporal locality
- Keeps recently used data
- More overhead (update on every access)
- Doesn't consider frequency

**Best For:** General-purpose, loops with temporal locality

---

#### **4.6.3 LFU (Least Frequently Used)**

**Concept:** Evict the entry that has been accessed the fewest times.

**Metadata Used:**
```cpp
int access_count;  
```

**Algorithm:**
```
ON ACCESS (hit or miss):
1. Increment line.access_count

ON MISS:
1. Find line with lowest access_count
2. Evict that line
3. Insert new data
4. Set access_count = 1
```

**Example:**
```
Cache State:
Line A: access_count = 1 (least frequent)
Line B: access_count = 10 (very frequent)
Line C: access_count = 5

New access (miss) → Evict Line A (lowest = 1)
```

**Characteristics:**
- Keeps "hot" data (frequently accessed)
- Good for stable working sets
- Slow to adapt to changes
- New data starts with count = 1 (disadvantaged)

**Best For:** Stable access patterns, long-running workloads

---

#### **Policy Comparison:**

| Scenario | FIFO | LRU | LFU | Winner |
|----------|------|-----|-----|--------|
| **Repeated access** | Bad | Good | Good | LRU/LFU |
| **Sequential scan** | Same | Same | Same | Tie |
| **Loop with working set** | Bad | Best | Good | LRU |
| **Stable hot data** | Bad | Good | Best | LFU |
| **Changing patterns** | Bad | Good | Bad | LRU |
| **Simple implementation** | Best | Good | Good | FIFO |

---

### 4.7 Miss Penalty and AMAT

#### **Average Memory Access Time (AMAT):**

AMAT measures the average time to access data, considering cache hits and misses.

**Formula:**
```
AMAT = Hit_Time + (Miss_Rate × Miss_Penalty)
```

**For Multi-Level Hierarchy:**
```
AMAT_total = Hit_Time_L1 + (Miss_Rate_L1 × AMAT_L2)

where:
AMAT_L2 = Hit_Time_L2 + (Miss_Rate_L2 × AMAT_L3)
AMAT_L3 = Hit_Time_L3 + (Miss_Rate_L3 × Memory_Time)
```

#### **Example Calculation:**

**Given:**
- L1: 1 cycle hit, 10% miss rate
- L2: 10 cycles hit, 20% miss rate
- L3: 40 cycles hit, 30% miss rate
- Memory: 200 cycles

**Calculate:**
```
AMAT_L3 = 40 + (0.3 × 200) = 40 + 60 = 100 cycles

AMAT_L2 = 10 + (0.2 × 100) = 10 + 20 = 30 cycles

AMAT_L1 = 1 + (0.1 × 30) = 1 + 3 = 4 cycles
```

**Result:** Average of **4 cycles per access**

**Speedup:** 200 / 4 = **50× faster** than direct memory access!

---

### 4.8 Cache Conflicts (Direct-Mapped Limitation)

#### **The Problem:**

In direct-mapped caches, each address maps to exactly ONE cache line. If two addresses map to the same line, they conflict.

**Example:**

For L1 (512 lines):
```
Address 0:     Index = (0 / 64) % 512 = 0
Address 32768: Index = (512 / 64) % 512 = 0

Both map to Line 0!
```

#### **What Happens:**
```
Step 1: access(0)
   → Line 0: [Tag=0, Valid=true]

Step 2: access(32768)
   → Line 0: [Tag=512, Valid=true]  (evicts address 0)

Step 3: access(0)
   → MISS! (Tag mismatch)
   → Line 0: [Tag=0, Valid=true]    (evicts address 32768)

Step 4: access(32768)
   → MISS! (Tag mismatch)
   → Repeating cycle...
```

**Result:** 0% hit rate despite repeated accesses!

#### **Conflict Addresses:**

Any addresses differing by `(Number_of_lines × Block_size)` conflict:
```
L1 conflicts every: 512 × 64 = 32,768 bytes

Examples:
0 ↔ 32768 ↔ 65536 ↔ 98304 ...
64 ↔ 32832 ↔ 65600 ↔ 98368 ...
```

#### **Solution (Not Implemented):**

**Set-associative caches:**
- 2-way: Each address can go to 2 lines (conflicts reduced 50%)
- 4-way: Each address can go to 4 lines (conflicts rare)
- Fully-associative: Address can go anywhere (no conflicts, but expensive)

---

## 5. Data Structures

### 5.1 Memory Allocator Data Structures

#### **MemoryBlock Structure:**
```cpp
struct MemoryBlock {
    Address start_address;    // Starting address (offset)
    Size size;                // Block size in bytes
    Size requested_size;      // Original allocation request
    bool is_free;             // Status: true = free, false = allocated
    BlockID block_id;         // Unique ID (-1 if free, ≥1 if allocated)
    
    MemoryBlock(Address start, Size sz, bool free, 
                BlockID id, Size req_size);
    
    Address end_address() const;
    Size get_internal_fragmentation() const;
};
```

**Why This Design?**
- All block info in one place
- Easy to traverse (contiguous vector)
- Simple to split/merge
- Tracks fragmentation data

---

#### **MemoryStats Structure:**
```cpp
struct MemoryStats {
    Size total_memory;              // Total memory size
    Size used_memory;               // Currently allocated
    Size free_memory;               // Currently free
    int total_allocations;          // Count of successful mallocs
    int total_deallocations;        // Count of successful frees
    int failed_allocations;         // Count of failed mallocs
    double utilization;             // used / total × 100%
    double external_fragmentation;  // % of unusable free space
    double internal_fragmentation;  // % of wasted space in allocated blocks
    
    void print() const;  
};
```

---

#### **MemoryAllocator Class:**
```cpp
class MemoryAllocator {
private:
    Size total_memory_size;              // Total memory
    AllocationStrategy strategy;         // Current strategy (First/Best/Worst)
    Size alignment;                      // Alignment requirement (1, 8, 16, ...)
    BlockID next_block_id;               // Counter for unique IDs
    vector<MemoryBlock> blocks;          // List of all blocks
    MemoryStats stats;                   // Statistics tracking
    
public:
    MemoryAllocator(Size memory_size, AllocationStrategy strat, Size align = 1);
    
    BlockID allocate(Size size);         // Allocate memory
    bool deallocate(BlockID block_id);   // Free memory
    
    void set_alignment(Size align);
    Size get_alignment() const;
    
    void dump_memory() const;
    MemoryStats get_stats() const;
    
private:
    int find_suitable_block(Size size);  // Strategy-specific search
    void split_block(int index, Size size);
    void coalesce_blocks();
    void update_stats();
};
```

**Design Rationale:**
- **Vector<MemoryBlock>:** Dynamic, ordered, efficient
- **Strategy Pattern:** Easy to switch algorithms
- **Encapsulation:** Private helpers, public interface

---

### 5.2 Cache Simulator Data Structures

#### **CacheLine Structure:**
```cpp
struct CacheLine {
    bool valid;              // Valid bit
    uint32_t tag;            // Address tag
    uint32_t data;           // Cached data
    bool modified;           // Dirty bit
    int timestamp;           // For LRU
    int access_count;        // For LFU
    int insertion_order;     // For FIFO
    
    CacheLine();             
    void reset();            
};
```

---

#### **CacheStats Structure:**
```cpp
struct CacheStats {
    int hits;                // Number of hits
    int misses;              // Number of misses
    int total_accesses;      // Total accesses
    double hit_ratio;        // hits / total × 100%
    
    void update_hit_ratio();
    void print(const std::string& cache_name) const;
    void reset();
};
```

---

#### **Cache Class:**
```cpp
class Cache {
private:
    std::string name;                    // "L1", "L2", "L3"
    Size cache_size;                     // Total size
    Size block_size;                     // Block size
    int num_lines;                       // Number of cache lines
    int offset_bits, index_bits, tag_bits;  // Address field sizes
    
    vector<CacheLine> lines;             // Cache storage (1D for direct-mapped)
    CacheReplacementPolicy policy;       // FIFO/LRU/LFU
    CacheStats stats;                    
    
    int current_time;                    
    int insertion_counter;               
    Cache* next_level;                   
    
public:
    Cache(const string& name, Size size, Size block_sz, 
          CacheReplacementPolicy pol);
    
    bool access(Address addr);                
    void write(Address addr, uint32_t data);  
    
    void set_next_level(Cache* next);
    void print_config() const;
    
    CacheStats get_stats() const;
    void print_stats() const;
    void reset_stats();
    
private:
    int get_line_index(Address addr) const;
    uint32_t get_tag(Address addr) const;
};
```

---

#### **CacheHierarchy Class:**
```cpp
class CacheHierarchy {
private:
    vector<Cache*> levels;      
    int memory_accesses;             
    
public:
    CacheHierarchy();
    
    void add_level(Cache* cache);
    bool access(Address addr);
    void write(Address addr, uint32_t data);
    
    void print_all_stats() const;
    void reset_all_stats();
    void print_hierarchy() const;
};
```

**Design Rationale:**
- **Vector of caches:** Flexible hierarchy
- **Linked levels:** Automatic miss propagation
- **Separate stats per level:** Detailed analysis

---

## 6. Algorithms and Implementation

### 6.1 Memory Allocation Algorithm
```
ALGORITHM: allocate(requested_size)
INPUT: requested_size (bytes to allocate)
OUTPUT: block_id (unique identifier) or -1 (failure)

1. Apply alignment:
   IF alignment > 1 THEN
       size = ROUND_UP(requested_size, alignment)
   ELSE
       size = requested_size
   END IF

2. Find suitable block based on strategy:
   block_index = find_suitable_block(size)
   
3. IF block_index == -1 THEN
       INCREMENT stats.failed_allocations
       RETURN -1
   END IF

4. Allocate block:
   block = blocks[block_index]
   block.is_free = false
   block.block_id = next_block_id++
   block.requested_size = requested_size
   
5. Split block if needed:
   IF block.size > size THEN
       split_block(block_index, size)
   END IF

6. Update statistics:
   update_stats()

7. RETURN block.block_id
```

---

### 6.2 Memory Deallocation Algorithm
```
ALGORITHM: deallocate(block_id)
INPUT: block_id (ID of block to free)
OUTPUT: success (boolean)

1. Find block:
   FOR each block IN blocks DO
       IF block.block_id == block_id THEN
           target = block
           BREAK
       END IF
   END FOR

2. IF target not found THEN
       RETURN false
   END IF

3. Free block:
   target.is_free = true
   target.block_id = -1
   target.requested_size = 0

4. Coalesce adjacent free blocks:
   coalesce_blocks()

5. Update statistics:
   update_stats()

6. RETURN true
```

---

### 6.3 Cache Access Algorithm
```
ALGORITHM: cache_access(address)
INPUT: address (memory address)
OUTPUT: hit (boolean)

1. Decompose address:
   index = get_line_index(address)
   tag = get_tag(address)

2. Get cache line:
   line = lines[index]

3. Check for hit:
   IF line.valid AND line.tag == tag THEN
       // Cache HIT
       INCREMENT stats.hits
       UPDATE_METADATA(line)  // LRU/LFU/FIFO
       RETURN true
   END IF

4. Cache MISS:
   INCREMENT stats.misses

5. Propagate to next level:
   IF next_level EXISTS THEN
       next_level.access(address)
   END IF

6. Bring data into cache:
   line.valid = true
   line.tag = tag
   line.data = address
   line.modified = false
   UPDATE_METADATA(line)

7. RETURN false
```

---

## 7. Limitations 

### 7.1 Memory Allocator Limitations

| Limitation | Description | Impact |
|------------|-------------|--------|
| **No threading** | Single-threaded only | Cannot simulate concurrent access |
| **Simplified addresses** | Uses offsets, not real pointers | Not realistic for actual OS |
| **No protection** | No bounds checking | Can't simulate segfaults |
| **Fixed size** | Set at initialization | Can't grow/shrink dynamically |
| **Linear search** | O(n) for finding blocks | Slow for many blocks |
| **No compaction** | Blocks don't move | Can't eliminate external fragmentation |

### 7.2 Cache Simulator Limitations

| Limitation | Description | Impact |
|------------|-------------|--------|
| **Direct-mapped only** | No set-associative | Can't study associativity effects |
| **Simplified data** | Stores address, not real data | Not fully realistic |
| **Write-through only** | No write-back | Higher write latency |
| **Fixed block size** | All levels use 64 bytes | Can't study block size impact |
| **No inclusion policy** | Doesn't model inclusive/exclusive | Simplified hierarchy |
| **Single core** | No multi-core simulation | Can't study coherence |

---




