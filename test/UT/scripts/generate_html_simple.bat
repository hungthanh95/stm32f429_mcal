@echo off
REM Simple HTML Report Generator for AUTOSAR Port Unit Tests

echo ====================================
echo AUTOSAR Port UT HTML Report Generator  
echo ====================================
echo.

REM Run tests and generate reports
echo Running tests and generating reports...
port_unit_tests.exe --gtest_output=xml:test_results.xml > test_output.txt 2>&1

REM Create simple HTML report
echo ^<!DOCTYPE html^> > test_report.html
echo ^<html^>^<head^> >> test_report.html
echo ^<title^>AUTOSAR Port Driver Unit Test Report^</title^> >> test_report.html
echo ^<style^>body{font-family:Arial;margin:20px}^</style^> >> test_report.html
echo ^</head^>^<body^> >> test_report.html
echo ^<h1^>AUTOSAR Port Driver Unit Test Report^</h1^> >> test_report.html
echo ^<h2^>Test Results^</h2^> >> test_report.html

REM Add timestamp
echo ^<p^>Generated: %DATE% %TIME%^</p^> >> test_report.html

REM Add test output
echo ^<h3^>Test Output^</h3^> >> test_report.html
echo ^<pre style="background:#f4f4f4;padding:10px"^> >> test_report.html
type test_output.txt >> test_report.html
echo ^</pre^> >> test_report.html

REM Add file links
echo ^<h3^>Generated Files^</h3^> >> test_report.html
echo ^<ul^> >> test_report.html
echo ^<li^>^<a href="test_results.xml"^>XML Report^</a^> - For CI/CD integration^</li^> >> test_report.html
echo ^<li^>^<a href="test_output.txt"^>Text Output^</a^> - Console output^</li^> >> test_report.html
echo ^</ul^> >> test_report.html

echo ^</body^>^</html^> >> test_report.html

echo.
echo ====================================
echo HTML Report Generated Successfully!
echo ====================================
echo.
echo Files created:
echo   test_report.html   - HTML visual report
echo   test_results.xml   - XML report for CI/CD
echo   test_output.txt    - Text output log
echo.
echo Open test_report.html in your browser to view results
pause
