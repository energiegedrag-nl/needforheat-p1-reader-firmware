#!/bin/sh
# Builds and runs the host tests (no device needed; Linux). Run from the repository root.
set -eu
OUT=${1:-build/host-tests}
mkdir -p "$OUT"
${CXX:-g++} -std=c++17 -O1 -I include -I test/host/stubs test/host/dsmr_timestamp_test.cpp -o "$OUT/dsmr_timestamp_test"
"$OUT/dsmr_timestamp_test"
${CXX:-g++} -std=c++17 -O1 -I include test/host/meter_wait_test.cpp -o "$OUT/meter_wait_test"
"$OUT/meter_wait_test"
${CXX:-g++} -std=c++17 -O1 -fsanitize=address -I include test/host/telegram_find_test.cpp -o "$OUT/telegram_find_test"
"$OUT/telegram_find_test"
