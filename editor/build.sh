#!/bin/bash

# cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux" && ./build/linux/editor


# ln -s build/linux/compile_commands.json .


cd ../share

./build.sh

cd ../editor

cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux"

./build/linux/editor
