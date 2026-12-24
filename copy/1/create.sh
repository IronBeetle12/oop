#!/bin/bash

rm -r build/
cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
cd build 
gcovr -r .. . -e CMakeFiles --html-details -o coverage.html
