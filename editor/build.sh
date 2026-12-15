#!/bin/bash

# cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux" && ./build/linux/editor


# ln -s build/linux/compile_commands.json .
# cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && \
# cmake --build "build/linux" && \
# ./build/linux/editor
#

rootDir=$(pwd)
shareDir=$rootDir/../share
shareBuildDir=$shareDir/build/

currentDir=$rootDir
currentBuildDir=$currentDir/build/

# Share
(
    cd "$shareDir" && cmake . -B "$shareBuildDir" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "$shareBuildDir"
)

# Current
(
    cd "$currentDir" && cmake . -B "$currentBuildDir" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "$currentBuildDir"
    ./build/editor
)
