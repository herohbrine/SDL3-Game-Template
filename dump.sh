#!/bin/bash

find include src -type f \( \
    -name '*.hpp' -o \
    -name '*.h' -o \
    -name '*.cpp' -o \
    -name '*.cc' \
\) | sort | while IFS= read -r file; do
    echo
    echo "========================================"
    echo "FILE: $file"
    echo "========================================"
    cat "$file"
    echo
done
