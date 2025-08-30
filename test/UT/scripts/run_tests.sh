#!/bin/bash
# Build and run Port module unit tests
# Copyright (C) 2025 STM32F4 Implementation

set -e

echo "=== Port Module Unit Tests Build Script ==="

# Create build directory
BUILD_DIR="build_test"
mkdir -p $BUILD_DIR
cd $BUILD_DIR

echo "Configuring CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Debug

echo "Building tests..."
make -j$(nproc)

echo "Running tests..."
./port_unit_tests --gtest_output=xml:test_results.xml

echo "Generating coverage report..."
make test_with_coverage

echo "=== Test Results ==="
if [ -f "test_results.xml" ]; then
    echo "Test results saved to: $BUILD_DIR/test_results.xml"
fi

if [ -d "coverage_report" ]; then
    echo "Coverage report generated in: $BUILD_DIR/coverage_report/"
    echo "Open coverage_report/index.html in a browser to view detailed coverage"
fi

echo "=== Tests completed successfully ==="
