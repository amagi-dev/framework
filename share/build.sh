#!/bin/bash

cmake -S . -B "build/linux" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON && cmake --build "build/linux" -j --verbose


