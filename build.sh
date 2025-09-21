#!/bin/bash
# build.sh - Build script for project

set -e

CXX=g++
CXXFLAGS="-std=c++17 -Wall -Wextra -O2"

SOURCES="assign1.cpp FileSystem.cpp HashMap.cpp Heap.cpp"

OUTPUT="assign1"

echo "Compiling project..."
$CXX $CXXFLAGS $SOURCES -o $OUTPUT

echo "Build successful. Run with ./assign1"
