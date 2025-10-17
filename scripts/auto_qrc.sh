#!/bin/bash

# auto_qrc.sh - Automatically generate .qrc resource files from directory structure
#
# This script scans the resources directory and generates Qt resource (.qrc) files
# for each subdirectory containing resource files.
#
# Usage:
#   ./scripts/auto_qrc.sh [options]
#
# Options:
#   -d, --dry-run       Show what would be done without making changes
#   -c, --clean         Remove existing .qrc files before generating new ones
#   -v, --verbose       Verbose output
#   -h, --help          Show this help message
#
# Example:
#   ./scripts/auto_qrc.sh              # Generate .qrc files
#   ./scripts/auto_qrc.sh --clean      # Clean and regenerate
#   ./scripts/auto_qrc.sh --dry-run    # Preview without changes

set -e  # Exit on error

# Script configuration
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$SCRIPT_DIR/.."
RESOURCES_BASE="$PROJECT_ROOT/resources"
ICONS_DIR="$RESOURCES_BASE/icons"

# Supported file extensions
RESOURCE_EXTENSIONS=("*.png" "*.jpg" "*.jpeg" "*.svg" "*.ico" "*.gif" "*.bmp")

# Command line options
DRY_RUN=0
CLEAN=0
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

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_verbose() {
    if [ $VERBOSE -eq 1 ]; then
        echo -e "${BLUE}[VERBOSE]${NC} $1"
    fi
}

# Function to show help
show_help() {
    cat << EOF
Usage: $0 [options]

Automatically generate Qt resource (.qrc) files from the resources directory structure.

Options:
  -d, --dry-run       Show what would be done without making changes
  -c, --clean         Remove existing .qrc files before generating new ones
  -v, --verbose       Verbose output
  -h, --help          Show this help message

Description:
  This script scans the resources directory and generates a .qrc file for each
  subdirectory containing resource files (images, icons, etc.).

  The generated .qrc files follow Qt's resource system format and can be
  directly used with qt_add_resources() in CMake.

Example:
  $0                  # Generate .qrc files
  $0 --clean          # Clean and regenerate all .qrc files
  $0 --dry-run        # Preview what would be generated

Project Structure:
  resources/
  └── icons/
      ├── draw/         → generates draw.qrc
      ├── file/         → generates file.qrc
      ├── modify/       → generates modify.qrc
      └── ...

EOF
}

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -d|--dry-run)
            DRY_RUN=1
            shift
            ;;
        -c|--clean)
            CLEAN=1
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

# Function to generate .qrc file header
generate_qrc_header() {
    local prefix=$1
    cat << EOF
<RCC>
    <qresource prefix="$prefix">
EOF
}

# Function to generate .qrc file footer
generate_qrc_footer() {
    cat << EOF
    </qresource>
</RCC>
EOF
}

# Function to find resource files in a directory
find_resource_files() {
    local dir=$1
    local files=()

    for ext in "${RESOURCE_EXTENSIONS[@]}"; do
        while IFS= read -r -d '' file; do
            files+=("$file")
        done < <(find "$dir" -maxdepth 1 -type f -name "$ext" -print0 2>/dev/null | sort -z)
    done

    printf '%s\n' "${files[@]}"
}

# Function to generate .qrc file for a directory
generate_qrc_file() {
    local subdir=$1
    local subdir_name=$(basename "$subdir")
    local qrc_file="$ICONS_DIR/${subdir_name}.qrc"
    local prefix="/icons/"

    print_verbose "Processing directory: $subdir"

    # Find all resource files
    local resource_files=()
    mapfile -t resource_files < <(find_resource_files "$subdir")

    if [ ${#resource_files[@]} -eq 0 ]; then
        print_warning "No resource files found in $subdir_name/, skipping"
        return 0
    fi

    print_info "Found ${#resource_files[@]} resource file(s) in $subdir_name/"

    if [ $DRY_RUN -eq 1 ]; then
        print_info "[DRY-RUN] Would generate: $qrc_file"
        for file in "${resource_files[@]}"; do
            local rel_path="${subdir_name}/$(basename "$file")"
            print_verbose "  - $rel_path"
        done
        return 0
    fi

    # Generate .qrc file
    {
        generate_qrc_header "$prefix"

        for file in "${resource_files[@]}"; do
            local filename=$(basename "$file")
            local rel_path="${subdir_name}/${filename}"
            echo "        <file>$rel_path</file>"
            print_verbose "  Added: $rel_path"
        done

        generate_qrc_footer
    } > "$qrc_file"

    print_success "Generated: $qrc_file"
}

# Function to clean existing .qrc files
clean_qrc_files() {
    print_info "Cleaning existing .qrc files..."

    local qrc_count=0
    while IFS= read -r -d '' qrc_file; do
        if [ $DRY_RUN -eq 1 ]; then
            print_info "[DRY-RUN] Would delete: $qrc_file"
        else
            rm -f "$qrc_file"
            print_verbose "Deleted: $qrc_file"
        fi
        qrc_count=$((qrc_count + 1))
    done < <(find "$ICONS_DIR" -maxdepth 1 -type f -name "*.qrc" -print0)

    if [ $qrc_count -eq 0 ]; then
        print_info "No existing .qrc files found"
    else
        print_success "Cleaned $qrc_count .qrc file(s)"
    fi
}

# Function to validate resources directory
validate_resources_dir() {
    if [ ! -d "$RESOURCES_BASE" ]; then
        print_error "Resources directory not found: $RESOURCES_BASE"
        exit 1
    fi

    if [ ! -d "$ICONS_DIR" ]; then
        print_error "Icons directory not found: $ICONS_DIR"
        exit 1
    fi
}

# Main function
main() {
    echo "=========================================="
    echo "Qt Resource File Generator"
    echo "=========================================="
    echo ""

    if [ $DRY_RUN -eq 1 ]; then
        print_warning "DRY-RUN MODE: No files will be modified"
        echo ""
    fi

    print_info "Project root: $PROJECT_ROOT"
    print_info "Resources directory: $RESOURCES_BASE"
    print_info "Icons directory: $ICONS_DIR"
    echo ""

    # Validate directories
    validate_resources_dir

    # Clean if requested
    if [ $CLEAN -eq 1 ]; then
        clean_qrc_files
        echo ""
    fi

    # Find all subdirectories in icons/
    print_info "Scanning for resource directories..."
    local subdirs=()
    while IFS= read -r -d '' dir; do
        subdirs+=("$dir")
    done < <(find "$ICONS_DIR" -mindepth 1 -maxdepth 1 -type d -print0 | sort -z)

    if [ ${#subdirs[@]} -eq 0 ]; then
        print_warning "No subdirectories found in $ICONS_DIR"
        exit 0
    fi

    print_success "Found ${#subdirs[@]} subdirectory(ies)"
    echo ""

    # Generate .qrc files for each subdirectory
    local generated_count=0
    for subdir in "${subdirs[@]}"; do
        generate_qrc_file "$subdir"
        generated_count=$((generated_count + 1))
        echo ""
    done

    echo "=========================================="
    if [ $DRY_RUN -eq 1 ]; then
        print_info "DRY-RUN completed. No files were modified."
    else
        print_success "Successfully processed $generated_count directory(ies)"
    fi
    echo "=========================================="
    echo ""

    # Show next steps
    if [ $DRY_RUN -eq 0 ]; then
        echo "Next steps:"
        echo "1. Review the generated .qrc files in: $ICONS_DIR"
        echo "2. Update CMakeLists.txt to include the new .qrc files"
        echo "3. Rebuild the project: cmake --build build"
        echo ""
        echo "Example CMakeLists.txt usage:"
        echo "  qt_add_resources(QT_RESOURCES"
        for subdir in "${subdirs[@]}"; do
            local subdir_name=$(basename "$subdir")
            echo "      \${CMAKE_SOURCE_DIR}/resources/icons/${subdir_name}.qrc"
        done
        echo "  )"
    fi
}

# Run main function
main

exit 0
