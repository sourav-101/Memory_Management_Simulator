#include "../../include/cache/cache.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// CACHE LINE IMPLEMENTATION
CacheLine::CacheLine() 
    : valid(false), tag(0), data(0), modified(false),
      timestamp(0), access_count(0), insertion_order(0) {
}

void CacheLine::reset() {
    valid = false;
    tag = 0;
    data = 0;
    modified = false;
    timestamp = 0;
    access_count = 0;
    insertion_order = 0;
}

CacheStats::CacheStats() 
    : hits(0), misses(0), total_accesses(0), hit_ratio(0.0) {
}

void CacheStats::update_hit_ratio() {
    if (total_accesses > 0) 
        hit_ratio = (double)hits/total_accesses*100.0;
    else 
        hit_ratio = 0.0;   
}

void CacheStats::print(const string& cache_name) const {
    cout << "  " << cache_name << " Cache:\n";
    cout << "    Hits:     " << setw(8) << hits << "\n";
    cout << "    Misses:   " << setw(8) << misses << "\n";
    cout << "    Accesses: " << setw(8) << total_accesses << "\n";
    cout << "    Hit Rate: " << fixed << setprecision(2) 
         << setw(7) << hit_ratio << "%\n";
}

void CacheStats::reset() {
    hits = 0;
    misses = 0;
    total_accesses = 0;
    hit_ratio = 0.0;
}

Cache::Cache(const string& cache_name, 
             Size size, 
             Size block_sz, 
             CacheReplacementPolicy pol)
    : name(cache_name), cache_size(size), block_size(block_sz), 
      policy(pol), current_time(0), insertion_counter(0), next_level(nullptr) {
    
    num_lines = cache_size/block_size;
    
    offset_bits = (int)log2(block_size);
    index_bits = (int)log2(num_lines);
    tag_bits = 32 - offset_bits - index_bits;
    
    lines.resize(num_lines);
    
    cout << name << " Cache initialized: " << cache_size << " bytes, " 
         << block_size << " byte blocks, direct-mapped\n";
}

int Cache::get_line_index(Address addr) const {
    uint32_t mask = (1 << index_bits) - 1;
    return (addr >> offset_bits) & mask;
}

uint32_t Cache::get_tag(Address addr) const {
    return addr >> (offset_bits + index_bits);
}

// CACHE ACCESS 
bool Cache::access(Address addr) {
    stats.total_accesses++;
    
    int line_index = get_line_index(addr);
    uint32_t tag = get_tag(addr);
    
    CacheLine& line = lines[line_index];
    
    if (line.valid && line.tag == tag) {
        stats.hits++;
        
        current_time++;
        line.timestamp = current_time;      
        line.access_count++;                
        
        stats.update_hit_ratio();
        return true;
    } 
    else {
        stats.misses++;
        
        if (next_level != nullptr) {
            next_level->access(addr);
        }
        
        line.valid = true;
        line.tag = tag;
        line.data = addr;  
        line.modified = false;  
        line.timestamp = ++current_time;
        line.access_count = 1;
        line.insertion_order = ++insertion_counter;
        
        stats.update_hit_ratio();
        return false;
    }
}

void Cache::write(Address addr, uint32_t data) {
    int line_index = get_line_index(addr);
    uint32_t tag = get_tag(addr);
    
    CacheLine& line = lines[line_index];
    
    line.valid = true;
    line.tag = tag;
    line.data = data;
    line.modified = true;  
    line.timestamp = ++current_time;
    line.access_count++;
    line.insertion_order = ++insertion_counter;
    
    if (next_level != nullptr)
        next_level->write(addr, data);
}

void Cache::set_next_level(Cache* next) {
    next_level = next;
}

void Cache::print_config() const {
    cout << "\n" << name << " Cache Configuration:\n";
    cout << "  Size:          " << cache_size << " bytes\n";
    cout << "  Block size:    " << block_size << " bytes\n";
    cout << "  Associativity: Direct-mapped\n";
    cout << "  Total lines:   " << num_lines << "\n";
    cout << "  Modified bit:  Supported\n";
    cout << "  Policy:        ";
    switch (policy) {
        case CacheReplacementPolicy::FIFO: cout << "FIFO\n"; break;
        case CacheReplacementPolicy::LRU: cout << "LRU\n"; break;
        case CacheReplacementPolicy::LFU: cout << "LFU\n"; break;
    }
}

CacheStats Cache::get_stats() const {
    return stats;
}

void Cache::print_stats() const {
    stats.print(name);
}

void Cache::reset_stats() {
    stats.reset();
    current_time = 0;
    insertion_counter = 0;

    for(auto& line: lines) {
        line.reset();
    }
}

CacheHierarchy::CacheHierarchy() : memory_accesses(0) {
}

CacheHierarchy::~CacheHierarchy() {
    for (Cache* cache : levels) {
        delete cache;
    }
}

void CacheHierarchy::add_level(Cache* cache) {
    if (!levels.empty()) {
        levels.back()->set_next_level(cache);
    }
    levels.push_back(cache);
}

bool CacheHierarchy::access(Address addr) {
    if (levels.empty()) {
        memory_accesses++;
        return false;
    }

    bool hit = levels[0]->access(addr);
    if (!hit)
        memory_accesses++;
    return hit;
}

void CacheHierarchy::write(Address addr, uint32_t data) {
    if (!levels.empty()) {
        levels[0]->write(addr, data);
    }
}

void CacheHierarchy::print_all_stats() const {
    cout << "\n========================================\n";
    cout << "     CACHE HIERARCHY STATISTICS\n";
    cout << "========================================\n\n";
    
    for (const Cache* cache : levels) {
        cache->print_stats();
        cout << "\n";
    }
    
    cout << "  Memory Accesses: " << memory_accesses << "\n";
    cout << "========================================\n";
}

void CacheHierarchy::reset_all_stats() {
    for (Cache* cache : levels) 
        cache->reset_stats();
    memory_accesses = 0;
}

void CacheHierarchy::print_hierarchy() const {
    cout << "\n========================================\n";
    cout << "       CACHE HIERARCHY CONFIG\n";
    cout << "========================================\n";
    
    for (const Cache* cache : levels) 
        cache->print_config();
    cout << "========================================\n";
}