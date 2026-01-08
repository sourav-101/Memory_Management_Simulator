#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include "../include/cache/cache.h"

using namespace std;

void print_help() {
    cout << "\n===== CACHE SIMULATOR COMMANDS =====\n";
    cout << "  init                  - Initialize default 3-level cache\n";
    cout << "  custom <L1> <L2> <L3> - Custom cache sizes (in KB)\n";
    cout << "  policy <fifo|lru|lfu> - Set replacement policy\n";
    cout << "  access <addr>         - Access memory address\n";
    cout << "  read <start> <count>  - Sequential read pattern\n";
    cout << "  write <addr> <data>   - Write to address\n";
    cout << "  random <count>        - Random access pattern\n";
    cout << "  stats                 - Show cache statistics\n";
    cout << "  reset                 - Reset statistics\n";
    cout << "  config                - Show cache configuration\n";
    cout << "  help                  - Show this help\n";
    cout << "  exit                  - Exit simulator\n\n";
}

int main() {
    CacheHierarchy* hierarchy = nullptr;
    CacheReplacementPolicy current_policy = CacheReplacementPolicy::FIFO;
    string line;
    
    cout << "======================================\n";
    cout << "    MULTILEVEL CACHE SIMULATOR\n";
    cout << "======================================\n";
    print_help();
    
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) 
            break;
        
        if (line.empty()) 
            continue;
    
        size_t start = line.find_first_not_of(" \t");
        if (start == string::npos) 
            continue;
    
        if (line[start] == '#') 
            continue;

        istringstream iss(line);
        string command;
        iss >> command;
        
        for (char& c : command) c = tolower(c);
        
        if (command == "exit" || command == "quit") {
            cout << "Goodbye!\n";
            delete hierarchy;
            break;
        }
        else if (command == "help") {
            print_help();
        }
        else if (command == "init") {
            delete hierarchy;
            hierarchy = new CacheHierarchy();
            
            // Default configuration:
            // L1: 32KB, 64-byte blocks
            // L2: 256KB, 64-byte blocks
            // L3: 8MB, 64-byte blocks
            
            Cache* l1 = new Cache("L1", 32 * 1024, 64, current_policy);
            Cache* l2 = new Cache("L2", 256 * 1024, 64, current_policy);
            Cache* l3 = new Cache("L3", 8 * 1024 * 1024, 64, current_policy);
            
            hierarchy->add_level(l1);
            hierarchy->add_level(l2);
            hierarchy->add_level(l3);
            
            cout << "3-level direct-mapped cache hierarchy initialized\n";
        }
        else if (command == "custom") {
            int l1_kb, l2_kb, l3_kb;
            if (iss >> l1_kb >> l2_kb >> l3_kb) {
                delete hierarchy;
                hierarchy = new CacheHierarchy();
                
                Cache* l1 = new Cache("L1", l1_kb * 1024, 64, current_policy);
                Cache* l2 = new Cache("L2", l2_kb * 1024, 64, current_policy);
                Cache* l3 = new Cache("L3", l3_kb * 1024, 64, current_policy);
                
                hierarchy->add_level(l1);
                hierarchy->add_level(l2);
                hierarchy->add_level(l3);
                
                cout << "Custom direct-mapped cache hierarchy initialized\n";
            } 
            else {
                cout << "Usage: custom <L1_KB> <L2_KB> <L3_KB>\n";
                cout << "Example: custom 32 256 8192\n";
            }
        }
        else if (command == "policy") {
            string pol;
            iss >> pol;
            for (char& c : pol) c = tolower(c);
            
            if (pol == "fifo") {
                current_policy = CacheReplacementPolicy::FIFO;
                cout << "Policy set to FIFO (reinitialize cache to apply)\n";
            } else if (pol == "lru") {
                current_policy = CacheReplacementPolicy::LRU;
                cout << "Policy set to LRU (reinitialize cache to apply)\n";
            } else if (pol == "lfu") {
                current_policy = CacheReplacementPolicy::LFU;
                cout << "Policy set to LFU (reinitialize cache to apply)\n";
            } else {
                cout << "Unknown policy. Use: fifo, lru, or lfu\n";
            }
        }
        else if (command == "access") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            Address addr;
            if (iss >> addr) {
                bool hit = hierarchy->access(addr);
                cout << "Access 0x" << hex << addr << dec;
                if (hit) 
                    cout << "HIT\n";
                else 
                    cout << "MISS\n";
            } 
            else {
                cout << "Usage: access <address>\n";
                cout << "Example: access 1000\n";
            }
        }
        else if (command == "read") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            Address start;
            int count;
            if (iss >> start >> count) {
                cout << "Sequential read from 0x" << hex << start 
                     << " for " << dec << count << " accesses:\n";
                
                int hits = 0;
                for (int i = 0; i < count; i++) {
                    if (hierarchy->access(start + i * 1)) {  // 64-byte stride
                        hits++;
                    }
                }
                
                cout << "  Hits: " << hits << "/" << count 
                     << " (" << fixed << setprecision(2) 
                     << (100.0 * hits / count) << "%)\n";
            } else {
                cout << "Usage: read <start_addr> <count>\n";
                cout << "Example: read 0 100\n";
            }
        }
        else if (command == "write") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            Address addr;
            uint32_t data;
            if (iss >> addr >> data) {
                hierarchy->write(addr, data);
                cout << "Written 0x" << hex << data << " to address 0x" 
                     << addr << dec << "\n";
            } else {
                cout << "Usage: write <address> <data>\n";
                cout << "Example: write 1000 42\n";
            }
        }
        else if (command == "random") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            int count;
            if (iss >> count) {
                cout << "Random access pattern (" << count << " accesses):\n";
                
                int hits = 0;
                for (int i = 0; i < count; i++) {
                    Address addr = (rand() % 10000)*64; 
                    if (hierarchy->access(addr)) {
                        hits++;
                    }
                }
                
                cout << "  Hits: " << hits << "/" << count 
                     << " (" << fixed << setprecision(2) 
                     << (100.0 * hits / count) << "%)\n";
            } 
            else {
                cout << "Usage: random <count>\n";
                cout << "Example: random 1000\n";
            }
        }
        else if (command == "stats") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            hierarchy->print_all_stats();
        }
        else if (command == "reset") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            hierarchy->reset_all_stats();
            cout << "Statistics reset\n";
        }
        else if (command == "config") {
            if (!hierarchy) {
                cout << "Initialize cache first (init or custom)\n";
                continue;
            }
            
            hierarchy->print_hierarchy();
        }
        else if (!command.empty()) 
            cout << "Unknown command. Type 'help'\n";
    }
    return 0;
}