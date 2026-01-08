CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I./include
BUILD_DIR = build
BIN_DIR = bin

ALLOCATOR_TARGET = $(BIN_DIR)/memsim.exe
CACHE_TARGET = $(BIN_DIR)/cachesim.exe

all: directories $(ALLOCATOR_TARGET) $(CACHE_TARGET)

directories:
	-@mkdir $(BUILD_DIR) 2>nul || echo >nul
	-@mkdir $(BIN_DIR) 2>nul || echo >nul

# MEMORY ALLOCATOR 
$(ALLOCATOR_TARGET): $(BUILD_DIR)/main.o $(BUILD_DIR)/memory_allocator.o $(BUILD_DIR)/types.o
	$(CXX) $(CXXFLAGS) $(BUILD_DIR)/main.o $(BUILD_DIR)/memory_allocator.o $(BUILD_DIR)/types.o -o $(ALLOCATOR_TARGET)
	@echo Memory allocator build successful!

$(BUILD_DIR)/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o $(BUILD_DIR)/main.o

$(BUILD_DIR)/memory_allocator.o: src/allocator/memory_allocator.cpp
	$(CXX) $(CXXFLAGS) -c src/allocator/memory_allocator.cpp -o $(BUILD_DIR)/memory_allocator.o

$(BUILD_DIR)/types.o: src/common/types.cpp
	$(CXX) $(CXXFLAGS) -c src/common/types.cpp -o $(BUILD_DIR)/types.o

# CACHE SIMULATOR
$(CACHE_TARGET): $(BUILD_DIR)/cache_main.o $(BUILD_DIR)/cache.o $(BUILD_DIR)/types.o
	$(CXX) $(CXXFLAGS) $(BUILD_DIR)/cache_main.o $(BUILD_DIR)/cache.o $(BUILD_DIR)/types.o -o $(CACHE_TARGET)
	@echo Cache simulator build successful!

$(BUILD_DIR)/cache_main.o: src/cache_main.cpp
	$(CXX) $(CXXFLAGS) -c src/cache_main.cpp -o $(BUILD_DIR)/cache_main.o

$(BUILD_DIR)/cache.o: src/cache/cache.cpp
	$(CXX) $(CXXFLAGS) -c src/cache/cache.cpp -o $(BUILD_DIR)/cache.o

# UTILITY TARGETS
clean:
	-@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR) 2>nul
	-@if exist $(BIN_DIR) rmdir /s /q $(BIN_DIR) 2>nul
	@echo Cleaned!

run-allocator: $(ALLOCATOR_TARGET)
	$(ALLOCATOR_TARGET)

run-cache: $(CACHE_TARGET)
	$(CACHE_TARGET)

.PHONY: all clean run-allocator run-cache directories