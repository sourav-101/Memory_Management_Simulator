#include <iostream>
#include <sstream>
#include <string>
#include "../include/allocator/memory_allocator.h"
using namespace std;

void print_help() {
    cout << "\n===== AVAILABLE COMMANDS =====\n";
    cout << "  init <size>           - Initialize memory\n";
    cout << "                          (strategy: first/best/worst)\n";
    cout << "  align <bytes>         - Set alignment (1=off,8,16,32...)\n";
    cout << "  malloc <size>         - Allocate memory\n";
    cout << "  free <id>             - Free block\n";
    cout << "  dump                  - Show memory state\n";
    cout << "  stats                 - Show statistics\n";
    cout << "  help                  - Show this help\n";
    cout << "  exit                  - Exit program\n\n";
}

int main() {
    MemoryAllocator* allocator = nullptr;
    string line;
    
    cout << "========================================\n";
    cout << "     MEMORY MANAGEMENT SIMULATOR\n";
    cout << "========================================\n";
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
            delete allocator;
            break;
        }
        else if (command == "align") {
            if (!allocator) {
                cout << "Initialize memory first\n";
                continue;
            }
            
            Size align;
            if (iss >> align && (align == 1 || (align > 1 && (align & (align - 1)) == 0))) 
                allocator->set_alignment(align);
            else 
                cout << "Alignment must be 1 or a power of 2 (2, 4, 8, 16, 32...)\n";
        }
        else if (command == "help") {
            print_help();
        }
        else if (command == "init") {
            Size size;
            string strat_str;
    
            if (iss >> size >> strat_str && size > 0) {
                for (char& c : strat_str) 
                    c = tolower(c);
        
                AllocationStrategy strat;
                if (strat_str == "first" || strat_str == "first_fit") 
                    strat = AllocationStrategy::FIRST_FIT;
                else if (strat_str == "best" || strat_str == "best_fit") 
                    strat = AllocationStrategy::BEST_FIT;
                else if (strat_str == "worst" || strat_str == "worst_fit") 
                    strat = AllocationStrategy::WORST_FIT;
                else {
                    cout << "Invalid strategy. Use: first, best, or worst\n";
                    continue;
                }
                delete allocator;
                allocator = new MemoryAllocator(size, strat, 1);
            }
            else {
                cout << "Usage: init <size> <strategy>\n";
                cout << "Example: init 1024 first\n";
            }
        }
        else if (command == "malloc") {
            if (!allocator) {
                cout << "Initialize memory first (init <size>)\n";
                continue;
            }
            
            Size size;
            if (iss >> size) 
                allocator->allocate(size);
            else 
                cout << "Usage: malloc <size>\n";
        }
        else if (command == "free") {
            if (!allocator) {
                cout << "Initialize memory first (init <size>)\n";
                continue;
            }
            
            BlockID id;
            if (iss >> id) 
                allocator->deallocate(id);
            else 
                cout << "Usage: free <block_id>\n";
        }
        else if (command == "dump") {
            if (!allocator) {
                cout << "Initialize memory first (init <size>)\n";
                continue;
            }
            allocator->dump_memory();
        }
        else if (command == "stats") {
            if (!allocator) {
                cout << "Initialize memory first (init <size>)\n";
                continue;
            }
            allocator->print_stats();
        }
        else if (!command.empty()) 
            cout << "Unknown command. Type 'help'\n";
    }
    return 0;
}