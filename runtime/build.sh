#!/bin/bash

# cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux"
# ln -s build/linux/compile_commands.json .

cd ../share

./build.sh

cd ../runtime

cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux"
cd app && dotnet publish -c Debug && ./bin/Debug/net10.0/linux-x64/publish/app
