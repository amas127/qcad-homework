#!/bin/env sh
find include -type f \( -name "*.h" -o -name "*.hpp" \) \
    -exec clang-format -i {} + \
    -print
find src -type f \( -name "*.c" -o -name "*.cpp" \) \
    -exec clang-format -i {} + \
    -print
