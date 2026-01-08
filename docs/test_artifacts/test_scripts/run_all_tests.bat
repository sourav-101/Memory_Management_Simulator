@echo off
echo ========================================
echo   COMPLETE TEST SUITE
echo   Memory Allocator + Cache Simulator
echo ========================================
echo.

echo Starting allocator tests...
echo.

REM Run allocator tests
call "%~dp0run_allocator_tests.bat"

echo.
echo Starting cache tests...
echo.

REM Run cache tests
call "%~dp0run_cache_tests.bat"

echo.
echo ========================================
echo   ALL TESTS COMPLETE
echo ========================================
pause