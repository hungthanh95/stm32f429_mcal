#!/usr/bin/env python3
"""
STM32F4 AUTOSAR MCAL Unit Tests - Enhanced Report Generator
Copyright (C) 2025 STM32F4 Implementation

Generates comprehensive HTML reports from Google Test XML output
"""

import os
import sys
import json
import xml.etree.ElementTree as ET
from datetime import datetime
from pathlib import Path

class TestReportGenerator:
    def __init__(self, reports_dir="reports", build_dir="build"):
        self.reports_dir = Path(reports_dir)
        self.build_dir = Path(build_dir)
        self.modules = ["port", "can", "dio", "mcu"]
        
    def parse_xml_results(self, xml_file):
        """Parse Google Test XML results"""
        try:
            tree = ET.parse(xml_file)
            root = tree.getroot()
            
            results = {
                'total_tests': 0,
                'passed_tests': 0,
                'failed_tests': 0,
                'execution_time': 0.0,
                'test_suites': []
            }
            
            # Parse test suites
            for testsuite in root.findall('testsuite'):
                suite_info = {
                    'name': testsuite.get('name', 'Unknown'),
                    'tests': int(testsuite.get('tests', 0)),
                    'failures': int(testsuite.get('failures', 0)),
                    'time': float(testsuite.get('time', 0)),
                    'test_cases': []
                }
                
                # Parse individual test cases
                for testcase in testsuite.findall('testcase'):
                    case_info = {
                        'name': testcase.get('name', 'Unknown'),
                        'classname': testcase.get('classname', 'Unknown'),
                        'time': float(testcase.get('time', 0)),
                        'status': 'PASSED'
                    }
                    
                    # Check for failures
                    failure = testcase.find('failure')
                    if failure is not None:
                        case_info['status'] = 'FAILED'
                        case_info['failure_message'] = failure.get('message', '')
                        case_info['failure_details'] = failure.text or ''
                    
                    suite_info['test_cases'].append(case_info)
                
                results['test_suites'].append(suite_info)
                results['total_tests'] += suite_info['tests']
                results['failed_tests'] += suite_info['failures']
                results['execution_time'] += suite_info['time']
            
            results['passed_tests'] = results['total_tests'] - results['failed_tests']
            return results
            
        except Exception as e:
            print(f"Error parsing {xml_file}: {e}")
            return None
    
    def generate_module_report(self, module_name, results):
        """Generate HTML report for a single module"""
        if not results:
            return f"<p>No results available for {module_name.upper()} module.</p>"
        
        # Calculate success rate
        success_rate = (results['passed_tests'] / results['total_tests'] * 100) if results['total_tests'] > 0 else 0
        
        # Determine status color
        status_color = "#28a745" if results['failed_tests'] == 0 else "#dc3545"
        
        html = f"""
        <div class="module-report">
            <h2 style="color: {status_color};">{module_name.upper()} Module Test Results</h2>
            
            <div class="summary-stats">
                <div class="stat-box">
                    <div class="stat-number">{results['total_tests']}</div>
                    <div class="stat-label">Total Tests</div>
                </div>
                <div class="stat-box passed">
                    <div class="stat-number">{results['passed_tests']}</div>
                    <div class="stat-label">Passed</div>
                </div>
                <div class="stat-box failed">
                    <div class="stat-number">{results['failed_tests']}</div>
                    <div class="stat-label">Failed</div>
                </div>
                <div class="stat-box">
                    <div class="stat-number">{success_rate:.1f}%</div>
                    <div class="stat-label">Success Rate</div>
                </div>
                <div class="stat-box">
                    <div class="stat-number">{results['execution_time']:.3f}s</div>
                    <div class="stat-label">Execution Time</div>
                </div>
            </div>
        """
        
        # Test suites details
        for suite in results['test_suites']:
            html += f"""
            <div class="test-suite">
                <h3>{suite['name']}</h3>
                <p>Tests: {suite['tests']}, Failures: {suite['failures']}, Time: {suite['time']:.3f}s</p>
                
                <table class="test-table">
                    <thead>
                        <tr>
                            <th>Test Case</th>
                            <th>Status</th>
                            <th>Time (s)</th>
                            <th>Details</th>
                        </tr>
                    </thead>
                    <tbody>
            """
            
            for case in suite['test_cases']:
                status_class = "passed" if case['status'] == 'PASSED' else "failed"
                details = ""
                if case['status'] == 'FAILED':
                    details = f"<details><summary>Failure Details</summary><pre>{case.get('failure_details', 'No details')}</pre></details>"
                
                html += f"""
                        <tr class="{status_class}">
                            <td>{case['name']}</td>
                            <td><span class="status-badge {status_class}">{case['status']}</span></td>
                            <td>{case['time']:.3f}</td>
                            <td>{details}</td>
                        </tr>
                """
            
            html += """
                    </tbody>
                </table>
            </div>
            """
        
        html += "</div>"
        return html
    
    def generate_full_report(self):
        """Generate complete HTML report for all modules"""
        # Parse results for all modules
        all_results = {}
        overall_stats = {
            'total_tests': 0,
            'passed_tests': 0,
            'failed_tests': 0,
            'total_time': 0.0,
            'modules_tested': 0
        }
        
        for module in self.modules:
            xml_file = self.reports_dir / f"{module}_test_results.xml"
            if xml_file.exists():
                results = self.parse_xml_results(xml_file)
                if results:
                    all_results[module] = results
                    overall_stats['total_tests'] += results['total_tests']
                    overall_stats['passed_tests'] += results['passed_tests']
                    overall_stats['failed_tests'] += results['failed_tests']
                    overall_stats['total_time'] += results['execution_time']
                    overall_stats['modules_tested'] += 1
        
        # Calculate overall success rate
        overall_success = (overall_stats['passed_tests'] / overall_stats['total_tests'] * 100) if overall_stats['total_tests'] > 0 else 0
        
        # Generate HTML report
        current_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        
        html_content = f"""
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>STM32F4 AUTOSAR MCAL Unit Test Report</title>
    <style>
        body {{
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            line-height: 1.6;
            color: #333;
            max-width: 1200px;
            margin: 0 auto;
            padding: 20px;
            background-color: #f5f5f5;
        }}
        
        .header {{
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 30px;
            border-radius: 10px;
            text-align: center;
            margin-bottom: 30px;
        }}
        
        .header h1 {{
            margin: 0;
            font-size: 2.5em;
        }}
        
        .header p {{
            margin: 10px 0 0 0;
            opacity: 0.9;
        }}
        
        .overall-stats {{
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }}
        
        .summary-stats {{
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
            gap: 15px;
            margin-bottom: 20px;
        }}
        
        .stat-box {{
            background: white;
            padding: 20px;
            border-radius: 8px;
            text-align: center;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
            border-left: 4px solid #007bff;
        }}
        
        .stat-box.passed {{
            border-left-color: #28a745;
        }}
        
        .stat-box.failed {{
            border-left-color: #dc3545;
        }}
        
        .stat-number {{
            font-size: 2em;
            font-weight: bold;
            color: #333;
        }}
        
        .stat-label {{
            color: #666;
            font-size: 0.9em;
            margin-top: 5px;
        }}
        
        .module-report {{
            background: white;
            margin-bottom: 30px;
            padding: 25px;
            border-radius: 8px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }}
        
        .test-suite {{
            margin-bottom: 25px;
            padding: 15px;
            background: #f8f9fa;
            border-radius: 5px;
        }}
        
        .test-table {{
            width: 100%;
            border-collapse: collapse;
            margin-top: 15px;
        }}
        
        .test-table th, .test-table td {{
            padding: 12px;
            text-align: left;
            border-bottom: 1px solid #ddd;
        }}
        
        .test-table th {{
            background-color: #343a40;
            color: white;
            font-weight: 600;
        }}
        
        .test-table tr.passed {{
            background-color: #d4edda;
        }}
        
        .test-table tr.failed {{
            background-color: #f8d7da;
        }}
        
        .status-badge {{
            padding: 4px 8px;
            border-radius: 4px;
            font-size: 0.8em;
            font-weight: bold;
        }}
        
        .status-badge.passed {{
            background-color: #28a745;
            color: white;
        }}
        
        .status-badge.failed {{
            background-color: #dc3545;
            color: white;
        }}
        
        details {{
            margin-top: 5px;
        }}
        
        summary {{
            cursor: pointer;
            color: #007bff;
            font-weight: bold;
        }}
        
        pre {{
            background: #f1f1f1;
            padding: 10px;
            border-radius: 4px;
            overflow-x: auto;
            font-size: 0.9em;
        }}
        
        .no-results {{
            text-align: center;
            color: #666;
            font-style: italic;
            padding: 40px;
        }}
        
        @media (max-width: 768px) {{
            .summary-stats, .overall-stats {{
                grid-template-columns: repeat(auto-fit, minmax(120px, 1fr));
            }}
            
            .test-table {{
                font-size: 0.9em;
            }}
        }}
    </style>
</head>
<body>
    <div class="header">
        <h1>STM32F4 AUTOSAR MCAL</h1>
        <p>Unit Test Report - Generated on {current_time}</p>
    </div>
    
    <div class="overall-stats">
        <div class="stat-box">
            <div class="stat-number">{overall_stats['modules_tested']}</div>
            <div class="stat-label">Modules Tested</div>
        </div>
        <div class="stat-box">
            <div class="stat-number">{overall_stats['total_tests']}</div>
            <div class="stat-label">Total Tests</div>
        </div>
        <div class="stat-box passed">
            <div class="stat-number">{overall_stats['passed_tests']}</div>
            <div class="stat-label">Passed Tests</div>
        </div>
        <div class="stat-box failed">
            <div class="stat-number">{overall_stats['failed_tests']}</div>
            <div class="stat-label">Failed Tests</div>
        </div>
        <div class="stat-box">
            <div class="stat-number">{overall_success:.1f}%</div>
            <div class="stat-label">Overall Success Rate</div>
        </div>
        <div class="stat-box">
            <div class="stat-number">{overall_stats['total_time']:.2f}s</div>
            <div class="stat-label">Total Execution Time</div>
        </div>
    </div>
        """
        
        # Add individual module reports
        if all_results:
            for module, results in all_results.items():
                html_content += self.generate_module_report(module, results)
        else:
            html_content += """
            <div class="no-results">
                <h2>No Test Results Found</h2>
                <p>No XML test result files were found in the reports directory.</p>
                <p>Please run the tests first using: <code>make test-all</code></p>
            </div>
            """
        
        html_content += """
</body>
</html>
        """
        
        # Write HTML report
        report_file = self.reports_dir / "test_report.html"
        self.reports_dir.mkdir(exist_ok=True)
        
        with open(report_file, 'w', encoding='utf-8') as f:
            f.write(html_content)
        
        print(f"HTML report generated: {report_file}")
        return report_file
    
    def generate_json_summary(self):
        """Generate JSON summary for CI/CD integration"""
        summary = {
            'timestamp': datetime.now().isoformat(),
            'modules': {},
            'overall': {
                'total_tests': 0,
                'passed_tests': 0,
                'failed_tests': 0,
                'success_rate': 0.0,
                'execution_time': 0.0
            }
        }
        
        for module in self.modules:
            xml_file = self.reports_dir / f"{module}_test_results.xml"
            if xml_file.exists():
                results = self.parse_xml_results(xml_file)
                if results:
                    summary['modules'][module] = {
                        'total_tests': results['total_tests'],
                        'passed_tests': results['passed_tests'],
                        'failed_tests': results['failed_tests'],
                        'success_rate': (results['passed_tests'] / results['total_tests'] * 100) if results['total_tests'] > 0 else 0,
                        'execution_time': results['execution_time']
                    }
                    
                    summary['overall']['total_tests'] += results['total_tests']
                    summary['overall']['passed_tests'] += results['passed_tests']
                    summary['overall']['failed_tests'] += results['failed_tests']
                    summary['overall']['execution_time'] += results['execution_time']
        
        if summary['overall']['total_tests'] > 0:
            summary['overall']['success_rate'] = summary['overall']['passed_tests'] / summary['overall']['total_tests'] * 100
        
        # Write JSON summary
        summary_file = self.reports_dir / "test_summary.json"
        with open(summary_file, 'w', encoding='utf-8') as f:
            json.dump(summary, f, indent=2)
        
        print(f"JSON summary generated: {summary_file}")
        return summary_file

def main():
    generator = TestReportGenerator()
    
    print("STM32F4 AUTOSAR MCAL Unit Test Report Generator")
    print("=" * 50)
    
    # Generate HTML report
    html_report = generator.generate_full_report()
    
    # Generate JSON summary
    json_summary = generator.generate_json_summary()
    
    print("Reports generated successfully!")
    print(f"View HTML report: {html_report}")
    print(f"JSON summary: {json_summary}")

if __name__ == "__main__":
    main()
