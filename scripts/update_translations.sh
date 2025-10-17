#!/bin/bash

# Script to update Qt translation files
# This script uses lupdate to extract translatable strings from source code

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_ROOT="$SCRIPT_DIR/.."
TRANSLATIONS_DIR="$PROJECT_ROOT/translations"
SRC_DIR="$PROJECT_ROOT/src"
INCLUDE_DIR="$PROJECT_ROOT/include"

echo "=== Updating Qt Translation Files ==="
echo "Project root: $PROJECT_ROOT"
echo "Translations directory: $TRANSLATIONS_DIR"
echo ""

# Check if lupdate is available (try different names)
LUPDATE_CMD=""
for cmd in lupdate lupdate6 lupdate-qt6; do
    if command -v $cmd &> /dev/null; then
        LUPDATE_CMD=$cmd
        break
    fi
done

if [ -z "$LUPDATE_CMD" ]; then
    echo "Error: lupdate not found. Please install Qt Linguist Tools."
    echo "Tried: lupdate, lupdate6, lupdate-qt6"
    exit 1
fi

echo "Using lupdate command: $LUPDATE_CMD"

# Create translations directory if it doesn't exist
mkdir -p "$TRANSLATIONS_DIR"

# Update Chinese translation file
echo "Updating Chinese (zh_CN) translations..."
$LUPDATE_CMD -recursive \
    "$SRC_DIR" \
    "$INCLUDE_DIR" \
    -ts "$TRANSLATIONS_DIR/qcad_zh_CN.ts" \
    -no-obsolete

if [ $? -eq 0 ]; then
    echo "✓ Successfully updated qcad_zh_CN.ts"
else
    echo "✗ Failed to update qcad_zh_CN.ts"
    exit 1
fi

echo ""
echo "=== Translation Update Complete ==="
echo ""
echo "Next steps:"
echo "1. Open Qt Linguist to translate strings:"
echo "   linguist $TRANSLATIONS_DIR/qcad_zh_CN.ts"
echo ""
echo "2. Rebuild the project to compile translations:"
echo "   cd $PROJECT_ROOT"
echo "   cmake -B build -DCMAKE_BUILD_TYPE=Debug"
echo "   cmake --build build"
echo ""
echo "3. Run the application with Chinese locale:"
echo "   LANG=zh_CN.UTF-8 ./bin/debug/qcad"
