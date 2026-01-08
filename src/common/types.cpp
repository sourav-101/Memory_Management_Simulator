#include "../../include/common/types.h"
#include <iostream>
#include <iomanip>
using namespace std;

MemoryBlock::MemoryBlock(Address start, Size sz, bool free, BlockID id, Size req_size)
    : start_address(start), size(sz), requested_size(req_size), is_free(free), block_id(id) {
}

Address MemoryBlock::end_address() const {
    return start_address+size-1;
}

Size MemoryBlock::get_internal_fragmentation() const {
    if (is_free) 
        return 0;
    return size-requested_size;
}

void MemoryStats::print() const {
    cout << "\n===========================================\n";
    cout << "       MEMORY STATISTICS REPORT\n";
    cout << "===========================================\n\n";
   
    cout << "MEMORY OVERVIEW:\n";
    cout << "  Total memory:        " << setw(8) << total_memory << " bytes\n";
    cout << "  Used memory:         " << setw(8) << used_memory << " bytes\n";
    cout << "  Free memory:         " << setw(8) << free_memory << " bytes\n";
    cout << "\n";
    
    cout << "ALLOCATION STATISTICS:\n";
    cout << "  Total allocations:   " << setw(8) << total_allocations << "\n";
    cout << "  Total deallocations: " << setw(8) << total_deallocations << "\n";
    cout << "  Failed allocations:  " << setw(8) << failed_allocations << "\n";
    
    int total_attempts = total_allocations + failed_allocations;
    double success_rate = 0.0;
    if (total_attempts > 0) 
        success_rate = (double)total_allocations/total_attempts*100.0;
    cout << "  Success rate:        " << fixed << setprecision(2) 
              << setw(8) << success_rate << "%\n";
    cout << "\n";
    
    cout << "FRAGMENTATION METRICS:\n";
    cout << "  Internal frag:       " << fixed << setprecision(2) 
              << setw(8) << internal_fragmentation << "%";
    cout << "\n";
    
    cout << "  External frag:       " << fixed << setprecision(2) 
              << setw(8) << external_fragmentation << "%";
    cout << "\n\n";
    
    cout << "MEMORY UTILIZATION:\n";
    cout << "  Utilization:         " << fixed << setprecision(2) 
              << setw(8) << utilization << "%\n";
    cout << "===========================================\n";
}
