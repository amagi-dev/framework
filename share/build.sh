#!/bin/bash

cmake -S . -B "build/linux" -G Ninja -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux" -j --verbose
