@echo off
REM Generate comprehensive test reports for AUTOSAR Port Unit Tests

echo ====================================
echo AUTOSAR Port UT Report Generator
echo ====================================
echo.

REM Run tests and generate XML report
echo Generating XML report...
port_unit_tests.exe --gtest_output=xml:test_results.xml

REM Generate JSON report
echo Generating JSON report...
port_unit_tests.exe --gtest_output=json:test_results.json

REM Generate text summary report
echo Generating summary report...
port_unit_tests.exe > test_summary.txt 2>&1

echo.
echo ====================================
echo Report Generation Completed
echo ====================================
echo.
echo Generated files:
echo   test_results.xml   - XML/JUnit format (for CI/CD)
echo   test_results.json  - JSON format  
echo   test_summary.txt   - Text summary
echo.
echo XML report can be used with:
echo   - Jenkins/GitHub Actions
echo   - VS Code Test Explorer
echo   - SonarQube analysis
echo.
pause
