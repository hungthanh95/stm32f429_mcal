import json
import xml.etree.ElementTree as ET
from datetime import datetime
import sys
import os

def generate_html_report():
    """Generate HTML report from test results"""
    
    # Read JSON results
    try:
        with open('test_results.json', 'r') as f:
            json_data = json.load(f)
    except FileNotFoundError:
        print("Error: test_results.json not found. Run tests first!")
        return
    
    # Parse test data
    testsuite = json_data['testsuites'][0]
    total_tests = testsuite['tests']
    failures = testsuite['failures']
    passed = total_tests - failures
    time_str = testsuite['time']
    # Remove 's' suffix if present and convert to float
    execution_time = float(time_str.rstrip('s')) if time_str.endswith('s') else float(time_str)
    
    # Generate HTML
    html_content = f"""
<!DOCTYPE html>
<html>
<head>
    <title>AUTOSAR Port Driver Unit Test Report</title>
    <style>
        body {{ font-family: Arial, sans-serif; margin: 20px; }}
        .header {{ background-color: #2c3e50; color: white; padding: 20px; border-radius: 5px; }}
        .summary {{ background-color: #ecf0f1; padding: 15px; margin: 20px 0; border-radius: 5px; }}
        .passed {{ color: #27ae60; font-weight: bold; }}
        .failed {{ color: #e74c3c; font-weight: bold; }}
        .test-case {{ margin: 10px 0; padding: 10px; border-left: 4px solid #3498db; }}
        .test-failed {{ border-left-color: #e74c3c; background-color: #fdf2f2; }}
        .test-passed {{ border-left-color: #27ae60; background-color: #f0fdf4; }}
        .failure-detail {{ background-color: #f8f9fa; padding: 10px; margin: 10px 0; border-radius: 3px; font-family: monospace; }}
        table {{ width: 100%; border-collapse: collapse; margin: 20px 0; }}
        th, td {{ padding: 12px; text-align: left; border-bottom: 1px solid #ddd; }}
        th {{ background-color: #34495e; color: white; }}
        .metric {{ display: inline-block; margin: 10px 20px; }}
    </style>
</head>
<body>
    <div class="header">
        <h1>🔧 AUTOSAR Port Driver Unit Test Report</h1>
        <p>Generated on {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}</p>
    </div>
    
    <div class="summary">
        <h2>📊 Test Summary</h2>
        <div class="metric">Total Tests: <strong>{total_tests}</strong></div>
        <div class="metric passed">Passed: {passed}</div>
        <div class="metric failed">Failed: {failures}</div>
        <div class="metric">Success Rate: <strong>{(passed/total_tests*100):.1f}%</strong></div>
        <div class="metric">Execution Time: <strong>{execution_time:.3f}s</strong></div>
    </div>
    
    <h2>🧪 Test Cases</h2>
    <table>
        <tr>
            <th>Test Name</th>
            <th>Status</th>
            <th>Time (ms)</th>
            <th>Details</th>
        </tr>
"""
    
    # Add test cases
    for test in testsuite['testsuite']:
        status = "PASSED" if test['result'] == "completed" and 'failures' not in test else "FAILED"
        status_class = "passed" if status == "PASSED" else "failed"
        
        # Handle time format (remove 's' suffix)
        test_time = test['time']
        test_time_float = float(test_time.rstrip('s')) if test_time.endswith('s') else float(test_time)
        time_ms = f"{test_time_float * 1000:.1f}"
        
        failures_detail = ""
        if 'failures' in test:
            for failure in test['failures']:
                failures_detail += f"<div class='failure-detail'>{failure['failure']}</div>"
        
        html_content += f"""
        <tr>
            <td>{test['name']}</td>
            <td class="{status_class}">{status}</td>
            <td>{time_ms}</td>
            <td>{failures_detail if failures_detail else "✅ Test passed"}</td>
        </tr>
"""
    
    html_content += """
    </table>
    
    <div class="summary">
        <h2>📝 Failed Tests Analysis</h2>
        <p><strong>Common Issues Found:</strong></p>
        <ul>
            <li>🔍 DET Error Reporting: Mock DET not capturing error calls correctly</li>
            <li>🔧 Pin Configuration: Pull resistor configuration mismatch</li>
            <li>🔄 Refresh Logic: GPIO initialization call count discrepancy</li>
        </ul>
        
        <h3>🛠️ Recommendations:</h3>
        <ul>
            <li>Review Port.c DET error reporting implementation</li>
            <li>Check Port_Init pin configuration logic</li>
            <li>Verify Port_RefreshPortDirection selective refresh mechanism</li>
        </ul>
    </div>
    
    <div class="summary">
        <h2>📋 Files Generated</h2>
        <ul>
            <li>📄 <code>test_results.xml</code> - JUnit format for CI/CD integration</li>
            <li>🔧 <code>test_results.json</code> - JSON format for automation</li>
            <li>🌐 <code>test_report.html</code> - This visual report</li>
        </ul>
    </div>
    
    <footer style="margin-top: 40px; padding: 20px; background-color: #95a5a6; color: white; text-align: center;">
        AUTOSAR Port Driver Unit Tests | STM32F4 MCAL Implementation
    </footer>
</body>
</html>
"""
    
    # Write HTML file
    with open('test_report.html', 'w') as f:
        f.write(html_content)
    
    print("✅ HTML report generated: test_report.html")
    print("🌐 Open test_report.html in your browser to view the report")

if __name__ == "__main__":
    generate_html_report()
