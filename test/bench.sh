#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -f "$tmp/probe"; rmdir "$tmp"' EXIT
c++ -std=c++17 -Wall -Wextra -Werror -Itest/bench test/bench/probe.cpp \
    bench/v24/src/main.cpp -o "$tmp/probe"
"$tmp/probe"
echo 'V2.4 simulated bus passed for 3 ACKs, each absent device and bus init failure'
