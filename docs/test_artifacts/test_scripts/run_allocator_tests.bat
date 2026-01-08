@echo off
echo ========================================
echo   MEMORY ALLOCATOR TEST SUITE
echo ========================================
echo.

pushd %~dp0..\..\..\

echo Running Workload 1: Basic Operations...
type docs\test_artifacts\allocator_workloads\workload_01_basic.txt | bin\memsim.exe > docs\test_artifacts\allocator_workloads\expected_outputs\workload_01_output.txt 2>&1
echo Done.
echo.

echo Running Workload 2: Fragmentation...
type docs\test_artifacts\allocator_workloads\workload_02_fragmentation.txt | bin\memsim.exe > docs\test_artifacts\allocator_workloads\expected_outputs\workload_02_output.txt 2>&1
echo Done.
echo.

echo Running Workload 3: Strategy Comparison...
type docs\test_artifacts\allocator_workloads\workload_03_strategies.txt | bin\memsim.exe > docs\test_artifacts\allocator_workloads\expected_outputs\workload_03_output.txt 2>&1
echo Done.
echo.

echo Running Workload 4: Alignment Testing...
type docs\test_artifacts\allocator_workloads\workload_04_alignment.txt | bin\memsim.exe > docs\test_artifacts\allocator_workloads\expected_outputs\workload_04_output.txt 2>&1
echo Done.
echo.

echo Running Workload 5: Coalescing Verification...
type docs\test_artifacts\allocator_workloads\workload_05_coalescing.txt | bin\memsim.exe > docs\test_artifacts\allocator_workloads\expected_outputs\workload_05_output.txt 2>&1
echo Done.
echo.

popd

echo ========================================
echo   ALL ALLOCATOR TESTS COMPLETE
echo ========================================
echo.
echo Results saved to: docs\test_artifacts\allocator_workloads\expected_outputs\
echo.
pause