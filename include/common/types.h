#ifndef TYPES_H
#define TYPES_H

#include <cstdint>
#include <vector>
#include <string>

using Address = uint32_t;
using Size = uint32_t;
using BlockID = int;

struct MemoryBlock {
    Address start_address;
    Size size;
    Size requested_size;
    bool is_free;
    BlockID block_id;
    
    MemoryBlock(Address start, Size sz, bool free = true, BlockID id = -1, Size req_size = 0);
    Address end_address() const;
    Size get_internal_fragmentation() const;
};

struct MemoryStats {
    Size total_memory;
    Size used_memory;
    Size free_memory;
    int total_allocations;
    int total_deallocations;
    int failed_allocations;
    double utilization;
    double external_fragmentation;
    double internal_fragmentation;
    
    void print() const;
};

enum class AllocationStrategy {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
};

struct CacheLine {
    bool valid;
    uint32_t tag;          
    uint32_t data;           
    bool modified;           
    int timestamp;           
    int access_count;        
    int insertion_order;     
    
    CacheLine();
    void reset();
};

struct CacheStats {
    int hits;
    int misses;
    int total_accesses;
    double hit_ratio;
    
    CacheStats();
    void update_hit_ratio();
    void print(const std::string& cache_name) const;
    void reset();
};

enum class CacheReplacementPolicy {
    FIFO,
    LRU,
    LFU
};

#endif