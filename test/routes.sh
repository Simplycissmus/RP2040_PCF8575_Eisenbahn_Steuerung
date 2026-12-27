#!/bin/sh
set -eu
tmp=$(mktemp -d)
trap 'rm -f "$tmp/logic" "$tmp/routes.js" "$tmp/cutoff"; rmdir "$tmp"' EXIT
c++ -std=c++17 -Itest/host -Isrc/firmware -include test/host/Arduino.h \
    test/host/routes.cpp src/firmware/StateManager.cpp src/firmware/Weichensteuerung.cpp \
    src/firmware/Haltepunktsteuerung.cpp -o "$tmp/logic"
"$tmp/logic" > "$tmp/routes.js"
if [ "${1:-}" = "--write" ]; then cp "$tmp/routes.js" webapp/routes.js; fi
diff -u webapp/routes.js "$tmp/routes.js"
c++ -std=c++17 -Wall -Wextra -Werror -DCARRIER24 -Itest/cutoff -Isrc/firmware \
    test/cutoff/check.cpp -o "$tmp/cutoff"
"$tmp/cutoff"
