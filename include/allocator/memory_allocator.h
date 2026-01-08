#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include "../common/types.h"
#include <vector>

class MemoryAllocator {
private:
    Size total_memory_size;
    std::vector<MemoryBlock> blocks;
    AllocationStrategy strategy;
    BlockID next_block_id;
    MemoryStats stats;
    Size alignment;

public:
    MemoryAllocator(Size memory_size, AllocationStrategy strat, Size align=1);
    void set_alignment(Size align);
    Size get_alignment() const;

    BlockID allocate(Size size);
    bool deallocate(BlockID block_id);
    
    void dump_memory() const;
    MemoryStats get_stats() const;
    void print_stats() const;
    
private:
    int find_free_block(Size size);
    void split_block(int block_index, Size size);
    void coalesce_blocks();
    void update_stats();
};

#endif 