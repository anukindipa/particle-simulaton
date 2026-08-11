#!/usr/sbin/bash

# build command
func_build() {
    echo "building...."
    cmake -S . -B build \
        -G Ninja \
        -DCMAKE_CXX_COMPILER=/usr/sbin/g++ \
        -DCMAKE_BUILD_TYPE=Debug \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    cmake --build build
}

# run command
func_run() {
    echo "running...."
    ./build/bin/main
}

# If no arguments are given then just run
if [ -z "$1" ]; then 
    func_run
else
    func_build
    func_run
fi
