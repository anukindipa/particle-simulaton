if ($args -notcontains "nobuild") {
    cmake -S . -B build -G Ninja `
        -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe `
        -DCMAKE_BUILD_TYPE=Debug `
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

    cmake --build build
}

if ($args -contains "run") {
    ./build/bin/main.exe
}
elseif ($args -contains "debug"){
    gdb --tui ./build/bin/main.exe
}
