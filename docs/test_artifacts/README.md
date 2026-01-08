# Test Artifacts

This directory contains input workloads, expected outputs, and test scripts for validating the memory management simulator.

## Running Tests

### Memory Allocator Tests:

**Single Workload:**
```powershell
Get-Content docs\test_artifacts\allocator_workloads\workload_01_basic.txt | .\bin\memsim.exe
```

**All Workloads:**
```powershell
cd docs\test_artifacts\test_scripts
.\run_allocator_tests.bat
```

### Cache Simulator Tests:

**Single Workload:**
```powershell
Get-Content docs\test_artifacts\cache_workloads\workload_01_locality.txt | .\bin\cachesim.exe
```

**All Workloads:**
```powershell
cd docs\test_artifacts\test_scripts
.\run_cache_tests.bat
```

## Test Workload Descriptions

### Allocator Workloads

| Workload | Purpose | Key Features |
|----------|---------|--------------|
| `workload_01_basic.txt` | Basic operations | Allocation, deallocation, coalescing |
| `workload_02_fragmentation.txt` | Fragmentation | Internal and external fragmentation |
| `workload_03_strategies.txt` | Strategy comparison | First/Best/Worst Fit differences |
| `workload_04_alignment.txt` | Alignment impact | Effect of alignment on waste |
| `workload_05_coalescing.txt` | Coalescing behavior | Block merging verification |

### Cache Workloads

| Workload | Purpose | Key Features |
|----------|---------|--------------|
| `workload_01_locality.txt` | Locality testing | Temporal and spatial locality |
| `workload_02_conflicts.txt` | Cache conflicts | Direct-mapped limitations |
| `workload_03_policies.txt` | Policy comparison | FIFO vs LRU vs LFU |
| `workload_04_hierarchy.txt` | Multi-level cache | Miss propagation |
| `workload_05_performance.txt` | Performance patterns | Sequential vs random access |

## Expected Outputs

Each workload has a corresponding expected output file showing correct behavior. Compare your output against these files to verify correctness.

---
