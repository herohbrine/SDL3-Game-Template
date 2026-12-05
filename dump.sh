#!/bin/bash

find src -type f | sort | while IFS= read -r file; do
    echo
    echo "========================================"
    echo "FILE: $file"
    echo "========================================"
    cat "$file"
    echo
done