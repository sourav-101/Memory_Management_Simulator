# Build Instructions

## Table of Contents

1. [System Requirements](#1-system-requirements)
2. [Prerequisites](#2-prerequisites)
3. [Installation Steps](#3-installation-steps)
4. [Building the Project](#4-building-the-project)
5. [Running the Simulators](#5-running-the-simulators)
6. [Troubleshooting](#6-troubleshooting)

---

## 1. System Requirements

### Minimum Requirements:

| Component | Requirement |
|-----------|-------------|
| **Operating System** | Windows 10/11 or Linux (Ubuntu 20.04+) |
| **RAM** | 2 GB minimum |
| **Disk Space** | 100 MB |
| **Compiler** | GCC 7.0+ or MinGW-w64 |
| **Make** | GNU Make 4.0+ |

### Recommended:

- Windows 10/11 with MSYS2
- 4 GB RAM
- Modern terminal (Windows Terminal, PowerShell 7+)

---

## 2. Prerequisites

### Windows (MSYS2/MinGW)

#### **Step 1: Install MSYS2**

1. Download MSYS2 from https://www.msys2.org/
2. Run the installer 
3. Follow installation wizard 
4. After installation, open MSYS2 terminal

#### **Step 2: Update MSYS2**
```bash
pacman -Syu
```


#### **Step 3: Install Build Tools**
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
```

#### **Step 4: Add to PATH**

Add to Windows PATH environment variable:
```
C:\msys64\mingw64\bin
```

**Verify Installation:**
```bash
g++ --version
mingw32-make --version
```

---

### Linux (Ubuntu)

#### **Install Build Essentials:**
```bash
sudo apt update
sudo apt install build-essential
```

**Verify Installation:**
```bash
g++ --version
make --version
```

---

## 3. Installation Steps

### **Download/Clone Project**

**Option A: From ZIP**
```bash
# Extract the ZIP file to desired location
cd Memory_Management_Simulator
```

**Option B: From Git**
```bash
git clone [repository-url]
cd Memory_Management_Simulator
```

---

## 4. Building the Project

### **Windows (MSYS2/MinGW)**

#### **Option 1: Using PowerShell**
```powershell
cd Memory_Management_Simulator

# Clean previous builds (if any)
mingw32-make clean

# Build both executables
mingw32-make

# Verify build
ls bin/
```

**Expected output:**
```
memsim.exe
cachesim.exe
```

---

#### **Option 2: Using MSYS2 Terminal**
```bash
cd /c/path/to/Memory_Management_Simulator

# Clean and build
make clean
make

# Verify
ls bin/
```

---

### **Linux**
```bash
cd Memory_Management_Simulator

# Clean previous builds
make clean

# Build
make

# Verify
ls -l bin/
```

**Expected output:**
```
memsim
cachesim
```

---

### **Build Targets**

The Makefile provides several targets:

| Command | Description |
|---------|-------------|
| `make` or `make all` | Build both simulators |
| `make clean` | Remove all build artifacts |
| `make run-allocator` | Build and run memory allocator |
| `make run-cache` | Build and run cache simulator |

**Examples:**
```bash
# Build everything
make

# Clean and rebuild
make clean
make

# Build and run allocator
make run-allocator

# Build and run cache
make run-cache
```

---

## 5. Running the Simulators

### **5.1 Memory Allocator Simulator**

#### **Windows (PowerShell):**
```powershell
.\bin\memsim.exe
```

#### **Linux:**
```bash
./bin/memsim
```

#### **Basic Commands:**
```
> init 1024 first         # Initialize 1KB memory with First Fit
> malloc 100              # Allocate 100 bytes
> malloc 200              # Allocate 200 bytes
> dump                    # Visualize memory
> stats                   # Show statistics
> free 1                  # Free block ID 1
> help                    # Show all commands
> exit                    # Exit simulator
```

---

### **5.2 Cache Simulator**

#### **Windows (PowerShell):**
```powershell
.\bin\cachesim.exe
```

#### **Linux:**
```bash
./bin/cachesim
```

#### **Basic Commands:**
```
> init                    # Initialize 3-level cache
> config                  # Show configuration
> access 0                # Access address 0
> read 0 100              # Sequential read (100 accesses)
> random 1000             # Random access (1000 accesses)
> stats                   # Show hit/miss statistics
> reset                   # Reset statistics
> help                    # Show all commands
> exit                    # Exit simulator
```

---

### **5.3 Running with Input Files**

#### **Memory Allocator with Input File:**

**Windows:**
```powershell
Get-Content test_input.txt | .\bin\memsim.exe
```

**Linux:**
```bash
cat test_input.txt | ./bin/memsim
```

or
```bash
./bin/memsim < test_input.txt
```

---

#### **Cache Simulator with Input File:**

**Windows:**
```powershell
Get-Content cache_test.txt | .\bin\cachesim.exe
```

**Linux:**
```bash
cat cache_test.txt | ./bin/cachesim
```

---

### **5.4 Redirecting Output to File**

**Windows:**
```powershell
Get-Content test_input.txt | .\bin\memsim.exe > output.txt
```

**Linux:**
```bash
./bin/memsim < test_input.txt > output.txt
```

---

## 6. Troubleshooting

### **Issue 1: `g++: command not found`**

**Problem:** Compiler not installed or not in PATH

**Solution (Windows):**
```bash
# Add to PATH:
C:\msys64\mingw64\bin

# Or install:
pacman -S mingw-w64-x86_64-gcc
```

**Solution (Linux):**
```bash
sudo apt install build-essential
```

---

### **Issue 2: `make: command not found`**

**Problem:** Make not installed

**Solution (Windows):**
```bash
pacman -S mingw-w64-x86_64-make
```

**Solution (Linux):**
```bash
sudo apt install make
```

---

### **Issue 3: "No such file or directory" when including headers**

**Problem:** Incorrect include paths or missing files

**Solution:**
```bash
# Verify project structure
ls include/
ls src/

# Rebuild from clean state
make clean
make
```

---

### **Issue 4: Executable not found after build**

**Problem:** Build failed or wrong directory

**Solution:**
```bash
# Check for errors during build
make clean
make

# Verify bin directory exists
ls bin/

# If missing, create it:
mkdir bin
make
```

---

### **Issue 5: "Permission denied" when running executable**

**Problem:** Executable doesn't have execute permission (Linux)

**Solution:**
```bash
chmod +x bin/memsim
chmod +x bin/cachesim
```

---

### **Issue 6: PowerShell execution policy error**

**Problem:** PowerShell script execution blocked

**Solution:**
```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

---

### **Issue 7: Build succeeds but executable crashes**

**Problem:** Runtime error or missing dependencies

**Solution:**
```bash
# Rebuild with debug symbols
make clean
g++ -g -std=c++11 -I./include src/*.cpp -o bin/memsim

# Run with debugger
gdb bin/memsim
```

---

### **Issue 8: Character encoding issues (strange symbols in output)**

**Problem:** Terminal encoding mismatch

**Solution (Windows PowerShell):**
```powershell
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
```

**Solution (Change output symbols):** 
Modify code to use ASCII characters instead of Unicode box-drawing characters.

---
