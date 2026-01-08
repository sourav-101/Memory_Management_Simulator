@echo off
echo ========================================
echo   CACHE SIMULATOR TEST SUITE
echo ========================================
echo.

pushd %~dp0..\..\..\

echo Running Workload 1: Locality Testing...
type docs\test_artifacts\cache_workloads\workload_01_locality.txt | bin\cachesim.exe > docs\test_artifacts\cache_workloads\expected_outputs\workload_01_output.txt 2>&1
echo Done.
echo.

echo Running Workload 2: Cache Conflicts...
type docs\test_artifacts\cache_workloads\workload_02_conflicts.txt | bin\cachesim.exe > docs\test_artifacts\cache_workloads\expected_outputs\workload_02_output.txt 2>&1
echo Done.
echo.

echo Running Workload 3: Replacement Policies...
type docs\test_artifacts\cache_workloads\workload_03_policies.txt | bin\cachesim.exe > docs\test_artifacts\cache_workloads\expected_outputs\workload_03_output.txt 2>&1
echo Done.
echo.

echo Running Workload 4: Cache Hierarchy...
type docs\test_artifacts\cache_workloads\workload_04_hierarchy.txt | bin\cachesim.exe > docs\test_artifacts\cache_workloads\expected_outputs\workload_04_output.txt 2>&1
echo Done.
echo.

echo Running Workload 5: Performance Patterns...
type docs\test_artifacts\cache_workloads\workload_05_performance.txt | bin\cachesim.exe > docs\test_artifacts\cache_workloads\expected_outputs\workload_05_output.txt 2>&1
echo Done.
echo.

popd

echo ========================================
echo   ALL CACHE TESTS COMPLETE
echo ========================================
echo.
echo Results saved to: docs\test_artifacts\cache_workloads\expected_outputs\
echo.
pause