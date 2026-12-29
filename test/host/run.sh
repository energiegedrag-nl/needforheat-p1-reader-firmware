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
${CC:-gcc} -O1 -g -Wall -fsanitize=address,undefined -I include -I test/host/stubs -c src/telegram_parse.c -o "$OUT/telegram_parse.o"
${CXX:-g++} -std=c++17 -O1 -g -fsanitize=address,undefined -I include test/host/telegram_parse_test.cpp "$OUT/telegram_parse.o" -o "$OUT/telegram_parse_test"
"$OUT/telegram_parse_test"
