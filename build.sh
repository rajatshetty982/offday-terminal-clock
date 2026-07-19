#!/bin/bash
mkdir -p build
gcc -Wall terminal-text-clock.c -o build/clock -lm
if [ $? -eq 0 ]; then
    ./build/clock
else
    echo "Compilation failed."
fi
