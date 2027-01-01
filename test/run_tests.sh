#!/usr/bin/env bash
# Builds and runs the host-side unit tests with g++. They need no Arduino toolchain: test/shim has
# stand-ins for the Arduino, Bluetooth and FreeRTOS headers. Usage: test/run_tests.sh   (from anywhere)
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
cxx="${CXX:-g++}"
flags=(-std=c++17 -Wall -Wextra -Wno-unused-parameter -Isrc -Itest/shim -pthread)

build_and_run() {   # name, sources...
  local name="$1"; shift
  echo "== $name"
  "$cxx" "${flags[@]}" -o "$out/$name" "$@"
  "$out/$name"
}

build_and_run status_format    test/test.cpp
build_and_run host_status      test/hs_test.cpp src/host_link/host_status.cpp
build_and_run stack_watch      test/sw_test.cpp src/status/stack_watch.cpp
build_and_run host_link        test/hl_test.cpp src/host_link/host_link.cpp src/host_link/host_status.cpp
build_and_run host_link_noring test/hl_noring.cpp src/host_link/host_link.cpp src/host_link/host_status.cpp
echo "all host tests passed"
