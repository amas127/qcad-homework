#!/usr/bin/env bash

# build_release.sh - Build QCAD in Release mode
#
# This script configures and builds the QCAD project in Release mode
# with Ninja as the build system.
#
# Usage:
#   ./scripts/build_release.sh [options]
#
# Options:
#   -c, --clean     Clean build directory before building
#   -v, --verbose   Verbose output
#   -h, --help      Show this help message

set -e  # Exit on error

# Script configuration
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$SCRIPT_DIR/.."
BUILD_DIR="$PROJECT_ROOT/build"

# Command line options
CLEAN_BUILD=0
VERBOSE=0

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

# Function to show help
show_help() {
    cat << EOF
Usage: $0 [options]

Build QCAD in Release mode with Ninja.

Options:
  -c, --clean     Clean build directory before building
  -v, --verbose   Verbose output from Ninja
  -h, --help      Show this help message

Example:
  $0              # Normal release build
  $0 --clean      # Clean and build
  $0 --verbose    # Build with verbose output

EOF
}

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -c|--clean)
            CLEAN_BUILD=1
            shift
            ;;
        -v|--verbose)
            VERBOSE=1
            shift
            ;;
        -h|--help)
            show_help
            exit 0
            ;;
        *)
            print_error "Unknown option: $1"
            show_help
            exit 1
            ;;
    esac
done

# Main build process
main() {
    echo "=========================================="
    echo "QCAD Release Build Script"
    echo "=========================================="
    echo ""

    print_info "Project root: $PROJECT_ROOT"
    print_info "Build directory: $BUILD_DIR"
    echo ""

    # Clean if requested
    if [ $CLEAN_BUILD -eq 1 ]; then
        print_warning "Cleaning build directory..."
        if [ -d "$BUILD_DIR" ]; then
            rm -rf "$BUILD_DIR"
            print_success "Build directory cleaned"
        else
            print_info "Build directory does not exist, nothing to clean"
        fi
        echo ""
    fi

    # Configure with CMake
    print_info "Configuring with CMake..."
    cmake \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
        -G Ninja \
        -B "$BUILD_DIR" \
        -S "$PROJECT_ROOT"

    if [ $? -ne 0 ]; then
        print_error "CMake configuration failed"
        exit 1
    fi

    print_success "CMake configuration completed"
    echo ""

    # Build with Ninja
    print_info "Building with Ninja..."

    if [ $VERBOSE -eq 1 ]; then
        ninja -C "$BUILD_DIR" -v
    else
        ninja -C "$BUILD_DIR"
    fi

    if [ $? -ne 0 ]; then
        print_error "Build failed"
        exit 1
    fi

    print_success "Build completed successfully"
    echo ""

    # Show binary location
    if [ -f "$PROJECT_ROOT/bin/release/qcad" ]; then
        print_success "Executable: $PROJECT_ROOT/bin/release/qcad"

        # Show binary size
        local size=$(du -h "$PROJECT_ROOT/bin/release/qcad" | cut -f1)
        print_info "Binary size: $size"

        echo ""
        echo "To run the application:"
        echo "  ./bin/release/qcad"
        echo ""
        echo "To run with Chinese locale:"
        echo "  LANG=zh_CN.UTF-8 ./bin/release/qcad"
    fi

    echo "=========================================="
}

# Run main function
main

exit 0
