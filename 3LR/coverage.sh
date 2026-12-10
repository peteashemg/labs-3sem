#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

BUILD_DIR=build-coverage
REPORT_DIR=coverage_report
IGNORE=inconsistent,unsupported,range,format,mismatch,gcov,source,empty,version,negative,unused

rm -rf "$BUILD_DIR" "$REPORT_DIR"
cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON -DBUILD_BENCHMARKS=OFF
cmake --build "$BUILD_DIR" -j
(cd "$BUILD_DIR" && ctest --output-on-failure)

lcov --directory "$BUILD_DIR" --capture --output-file coverage.info \
     --rc branch_coverage=1 --ignore-errors "$IGNORE" 2>/dev/null
lcov --remove coverage.info '/usr/*' '*/tests/*' '*/_deps/*' '*/Library/*' \
     --output-file coverage_filtered.info --rc branch_coverage=1 \
     --ignore-errors "$IGNORE" 2>/dev/null

genhtml coverage_filtered.info --output-directory "$REPORT_DIR" \
        --branch-coverage --legend --ignore-errors "$IGNORE" 2>/dev/null

echo "HTML-отчёт: $REPORT_DIR/index.html"
