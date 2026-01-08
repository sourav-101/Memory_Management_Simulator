#ifndef CACHE_H
#define CACHE_H

#include "../common/types.h"
#include <vector>
#include <string>
using namespace std;

class Cache {
private:
    string name;                    
    Size cache_size;                     
    Size block_size;         

    CacheReplacementPolicy policy;
    int num_lines;                       
    int offset_bits;                     
    int index_bits;                      
    int tag_bits;                 

    vector<CacheLine> lines;
    int current_time;
    int insertion_counter; 

    CacheStats stats;
    Cache* next_level;

public:
    Cache(const string& cache_name, 
          Size size, 
          Size block_sz, 
          CacheReplacementPolicy pol);
    
    void set_next_level(Cache* next);
    bool access(Address addr);         
    void write(Address addr, uint32_t data);
    
    CacheStats get_stats() const;
    void print_stats() const;
    void reset_stats();
    void print_config() const;

private:
    int get_line_index(Address addr) const;
    uint32_t get_tag(Address addr) const;
};

class CacheHierarchy {
private:
    vector<Cache*> levels;
    int memory_accesses;

public:
    CacheHierarchy();
    ~CacheHierarchy();
    void add_level(Cache* cache);
    bool access(Address addr);
    void write(Address addr, uint32_t data);
    void print_all_stats() const;
    void reset_all_stats();
    void print_hierarchy() const;
};

#endif