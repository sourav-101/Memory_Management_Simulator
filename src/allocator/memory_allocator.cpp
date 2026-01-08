#include "../../include/allocator/memory_allocator.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <climits>
using namespace std;

MemoryAllocator::MemoryAllocator(Size memory_size, AllocationStrategy strat, Size align)
    : total_memory_size(memory_size), 
      strategy(strat), 
      next_block_id(1),
      alignment(align) {

    // Starting with one free block
    blocks.push_back(MemoryBlock(0, memory_size, true, -1, 0));
    
    stats.total_memory = memory_size;
    stats.used_memory = 0;
    stats.free_memory = memory_size;
    stats.total_allocations = 0;
    stats.total_deallocations = 0;
    stats.failed_allocations = 0;
    stats.utilization = 0.0;
    stats.external_fragmentation = 0.0;
    stats.internal_fragmentation = 0.0;
    
    cout << "Memory initialized: " << memory_size << " bytes\n";

    if (alignment > 1)
        cout << "Alignment: " << alignment << " bytes\n";

    const char* strategy_names[] = {"First Fit", "Best Fit", "Worst Fit"};
    cout << "Strategy: " << strategy_names[static_cast<int>(strat)] << "\n";
}

void MemoryAllocator::set_alignment(Size align) {
    alignment = align;
    if (align > 1) 
        cout << "Alignment set to: " << align << " bytes\n";
    else 
        cout << "Alignment disabled (Exact Fit)\n";
}

Size MemoryAllocator::get_alignment() const {
    return alignment;
}

// IMPLEMENTING THE ALLOCATION ALGORITHMS
int MemoryAllocator::find_free_block(Size size) {
    int selected_index = -1;
    
    switch(strategy) {

        // FIRST FIT: Allocating the first block that is big enough
        case AllocationStrategy::FIRST_FIT: {
            for (size_t i = 0; i<blocks.size(); i++) {
                if (blocks[i].is_free && blocks[i].size>=size) {
                    selected_index = i;
                    break; 
                }
            }
            break;
        }
        
        // BEST FIT: Allocating the smallest block that is big enough
        case AllocationStrategy::BEST_FIT: {
            Size best_size = UINT_MAX;
            for (size_t i = 0; i<blocks.size(); i++) {
                if (blocks[i].is_free && blocks[i].size>=size) {
                    if (blocks[i].size<best_size) {
                        best_size = blocks[i].size;
                        selected_index = i;
                    }
                }
            }
            break;
        }
        
        // WORST FIT: Allocating the largest block 
        case AllocationStrategy::WORST_FIT: {
            Size worst_size = 0;
            for (size_t i = 0; i<blocks.size(); i++) {
                if (blocks[i].is_free && blocks[i].size>=size) {
                    if (blocks[i].size>worst_size) {
                        worst_size = blocks[i].size;
                        selected_index = i;
                    }
                }
            }
            break;
        }
        
        default:
            break;
    }
    return selected_index;
}

// SPLITTING BLOCK TO FIT REQUEST 
void MemoryAllocator::split_block(int block_index, Size size) {
    MemoryBlock& block = blocks[block_index];
    
    if (block.size == size) 
        return;
    
    Address leftover_start = block.start_address + size;
    Size leftover_size = block.size - size;
    MemoryBlock leftover(leftover_start, leftover_size, true, -1, 0);

    block.size = size;
    blocks.insert(blocks.begin() + block_index + 1, leftover);
}

// ALLOCATING MEMORY
BlockID MemoryAllocator::allocate(Size size) {
    if (size<=0) {
        cout << "Error: Cannot allocate " << size << " bytes\n";
        stats.failed_allocations++;
        return -1;
    }
    Size requested_size = size;
    if (alignment > 1) 
        size = ((size+alignment-1)/alignment)*alignment;

    int block_index = find_free_block(size);
    
    if (block_index==-1) {
        cout << "Allocation failed: No suitable block found for " << size << " bytes\n";
        stats.failed_allocations++;
        update_stats();
        return -1;
    }
    
    split_block(block_index, size);
    
    blocks[block_index].is_free = false;
    blocks[block_index].block_id = next_block_id;
    blocks[block_index].requested_size = requested_size;
    
    BlockID allocated_id = next_block_id;
    next_block_id++;
    stats.total_allocations++;
    
    cout << "Allocated: Block ID=" << allocated_id 
         << ", Address=0x" << hex << setw(4) << setfill('0') << blocks[block_index].start_address << dec 
         << ", Size=" << size << " bytes\n";
    
    update_stats();
    return allocated_id;
}

// COALESCE ADJACENT FREE BLOCKS
void MemoryAllocator::coalesce_blocks() {
    bool merged = true;
    int merge_count = 0;
    while (merged) {
        merged = false;    
        for (size_t i = 0; i<blocks.size()-1; i++) {
            if (blocks[i].is_free && blocks[i + 1].is_free) 
            {
                blocks[i].size += blocks[i + 1].size;
                blocks.erase(blocks.begin() + i + 1);
                merged = true;
                merge_count++;
                break; 
            }
        }
    }
    if (merge_count>0)
        cout << "Coalesced " << merge_count << " adjacent free blocks\n";
}

// DEALLOCATING MEMORY
bool MemoryAllocator::deallocate(BlockID block_id) {
    for (size_t i = 0; i<blocks.size(); i++) {
        if (blocks[i].block_id == block_id && !blocks[i].is_free) 
        {
            blocks[i].is_free = true;
            blocks[i].block_id = -1;
            cout << "Freed: Block ID=" << block_id << "\n";
            coalesce_blocks();
            stats.total_deallocations++;
            update_stats();
            return true;
        }
    }
    cout << "Error: Block ID=" << block_id << " not found or already free\n";
    return false;
}

// UPDATING STATISTICS
void MemoryAllocator::update_stats() {
    Size used = 0;
    Size free = 0;
    Size largest_free = 0;
    Size internal_frag = 0;  
    Size total_requested = 0;  
    
    for (const auto& block : blocks) 
    {
        if (block.is_free) {
            free += block.size;
            if (block.size > largest_free) 
                largest_free = block.size;
        } 
        else {
            used += block.size;
            internal_frag += block.get_internal_fragmentation();  
            total_requested += block.requested_size;  
        }
    }
    stats.used_memory=used;
    stats.free_memory=free;
    stats.utilization=(double)used/total_memory_size*100.0;

    if (free>0)
        stats.external_fragmentation = (double)(free-largest_free)/free * 100.0;
    else
        stats.external_fragmentation = 0.0;

    if (used>0)
        stats.internal_fragmentation = (double)internal_frag/used*100.0;
    else
        stats.internal_fragmentation = 0.0;
}

void MemoryAllocator::dump_memory() const {
    cout << "\n===========================================\n";
    cout << "         MEMORY VISUALIZATION\n";
    cout << "===========================================\n\n";
    
    int free_count = 0;
    int used_count = 0;
    Size total_free_size = 0;
    Size total_used_size = 0;
    Size total_requested_size = 0;
    Size total_internal_waste = 0;
    
    for (const auto& block : blocks) {
        cout << "[0x" << hex << setw(4) << setfill('0') 
             << block.start_address << "-0x" << setw(4) << setfill('0') 
             << block.end_address() << "] " << dec;
        
        if (block.is_free) {
            cout << "FREE";
            free_count++;
            total_free_size += block.size;
        } 
        else {
            cout << "USED (ID=" << setw(2) << block.block_id << ")";
            used_count++;
            total_used_size += block.size;
            total_requested_size += block.requested_size;
        }
        cout << " [" << setw(5) << block.size << " bytes]\n";
    }

    cout << "\n-------------------------------------------\n";
    cout << "ALLOCATED BLOCKS:\n";
    cout << "  Count:           " << used_count << " block(s)\n";
    cout << "  Total size:      " << total_used_size << " bytes\n";

    cout << "\nFREE BLOCKS:\n";
    cout << "  Count:           " << free_count << " block(s)\n";
    cout << "  Total size:      " << total_free_size << " bytes\n";
    
    Size largest_free = 0;
    for (const auto& block : blocks) {
        if (block.is_free && block.size>largest_free) {
            largest_free = block.size;
        }
    }
    cout << "  Largest block:   " << largest_free << " bytes\n";
    
    cout << "\n-------------------------------------------\n";
    cout << "FRAGMENTATION SUMMARY:\n";
    cout << "  Internal: ";
    if (total_internal_waste>0 && total_used_size>0) {
        double internal_pct = (double)total_internal_waste/total_used_size*100.0;
        cout << total_internal_waste << " bytes wasted in allocated blocks ("
             << fixed << setprecision(2) << internal_pct << "%)\n";
        cout << "            (Requested: " << total_requested_size 
             << " bytes, Allocated: " << total_used_size << " bytes)\n";
    } 
    else 
        cout << "None\n";

    cout << "  External: ";
    if (free_count > 1 && total_free_size > 0) {
        Size external_waste = total_free_size - largest_free;
        double external_pct = (double)external_waste / total_free_size * 100.0;
        cout << external_waste << " bytes scattered across " 
                 << (free_count - 1) << " small block(s) ("
                 << fixed << setprecision(2) << external_pct << "%)\n";
    }
    else if (free_count == 0) 
        cout << "Memory full\n";
    else 
        cout << "None\n";
    
    cout << "===========================================\n";
}

MemoryStats MemoryAllocator::get_stats() const {
    return stats;
}

void MemoryAllocator::print_stats() const {
    stats.print();
}