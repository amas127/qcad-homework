#!/usr/bin/env bash

# auto_translate.sh - Automatically translate Qt .ts files using translate-shell
#
# This script automatically translates unfinished entries in Qt translation files
# using translate-shell (trans command).
#
# Usage:
#   ./scripts/auto_translate.sh [options]
#
# Options:
#   -d, --dry-run       Show what would be translated without making changes
#   -f, --force         Translate all entries, even finished ones
#   -s, --source LANG   Source language (default: en)
#   -t, --target LANG   Target language (default: zh-CN)
#   -v, --verbose       Verbose output
#   -h, --help          Show this help message
#
# Requirements:
#   - translate-shell (https://github.com/soimort/translate-shell)
#     Install: sudo dnf install translate-shell  (or apt, brew, etc.)

set -e  # Exit on error

# Script configuration
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$SCRIPT_DIR/.."
TRANSLATIONS_DIR="$PROJECT_ROOT/translations"
TS_FILE="$TRANSLATIONS_DIR/qcad_zh_CN.ts"

# Command line options
DRY_RUN=0
FORCE=0
SOURCE_LANG="en"
TARGET_LANG="zh-CN"
VERBOSE=0

# Statistics
TOTAL_ENTRIES=0
TRANSLATED_COUNT=0
SKIPPED_COUNT=0
FAILED_COUNT=0

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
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
        echo -e "${CYAN}[VERBOSE]${NC} $1"
    fi
}

# Function to show help
show_help() {
    cat << EOF
Usage: $0 [options]

Automatically translate unfinished entries in Qt .ts files using translate-shell.

Options:
  -d, --dry-run       Preview translations without modifying files
  -f, --force         Translate all entries, including finished ones
  -s, --source LANG   Source language (default: en)
  -t, --target LANG   Target language (default: zh-CN)
  -v, --verbose       Show detailed translation process
  -h, --help          Show this help message

Examples:
  $0                              # Translate unfinished entries
  $0 --dry-run                    # Preview without changes
  $0 --force                      # Re-translate all entries
  $0 -s en -t ja                  # Translate to Japanese
  $0 --verbose --dry-run          # Verbose preview mode

Requirements:
  translate-shell must be installed:
    Fedora/RHEL:  sudo dnf install translate-shell
    Ubuntu/Debian: sudo apt install translate-shell
    macOS:        brew install translate-shell

Translation File:
  $TS_FILE

EOF
}

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -d|--dry-run)
            DRY_RUN=1
            shift
            ;;
        -f|--force)
            FORCE=1
            shift
            ;;
        -s|--source)
            SOURCE_LANG="$2"
            shift 2
            ;;
        -t|--target)
            TARGET_LANG="$2"
            shift 2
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

# Check if translate-shell is installed
check_dependencies() {
    if ! command -v trans &> /dev/null; then
        print_error "translate-shell (trans) is not installed!"
        echo ""
        echo "Install it using:"
        echo "  Fedora/RHEL:  sudo dnf install translate-shell"
        echo "  Ubuntu/Debian: sudo apt install translate-shell"
        echo "  macOS:        brew install translate-shell"
        echo ""
        echo "Or visit: https://github.com/soimort/translate-shell"
        exit 1
    fi
}

# Validate translation file exists
validate_ts_file() {
    if [ ! -f "$TS_FILE" ]; then
        print_error "Translation file not found: $TS_FILE"
        exit 1
    fi
}

# Escape special characters for sed
escape_sed() {
    echo "$1" | sed 's/[&/\]/\\&/g'
}

# Translate text using translate-shell
translate_text() {
    local text="$1"
    local result

    print_verbose "Translating: $text"

    # Use translate-shell to translate
    # -brief: brief output (translation only)
    # -no-warn: suppress warnings
    result=$(trans -brief -no-warn :"${TARGET_LANG}" "$text" 2>/dev/null || echo "")

    if [ -z "$result" ]; then
        print_verbose "Translation failed, retrying without brief mode..."
        result=$(trans :"${TARGET_LANG}" "$text" 2>/dev/null | head -1 || echo "")
    fi

    echo "$result"
}

# Extract source text from a message block
extract_source_text() {
    local line="$1"
    echo "$line" | sed -n 's/.*<source>\(.*\)<\/source>.*/\1/p'
}

# Check if translation is unfinished
is_unfinished() {
    local line="$1"
    echo "$line" | grep -q 'type="unfinished"'
}

# Check if translation is empty
is_empty_translation() {
    local line="$1"
    echo "$line" | grep -qE '<translation[^>]*></translation>'
}

# Process translation file
process_ts_file() {
    local temp_file="${TS_FILE}.tmp"
    local in_message=0
    local current_source=""
    local line_number=0

    print_info "Processing translation file: $TS_FILE"
    echo ""

    while IFS= read -r line; do
        line_number=$((line_number + 1))

        # Check if we're entering a message block
        if echo "$line" | grep -q '<message>'; then
            in_message=1
            current_source=""
        fi

        # Extract source text if we're in a message block
        if [ $in_message -eq 1 ] && echo "$line" | grep -q '<source>'; then
            current_source=$(extract_source_text "$line")
            TOTAL_ENTRIES=$((TOTAL_ENTRIES + 1))
            print_verbose "Found source text at line $line_number: $current_source"
        fi

        # Check if we need to translate this line
        if [ $in_message -eq 1 ] && [ -n "$current_source" ]; then
            if is_unfinished "$line" || is_empty_translation "$line" || [ $FORCE -eq 1 ]; then
                # Skip if it's already translated and we're not forcing
                if [ $FORCE -eq 0 ] && ! is_unfinished "$line" && ! is_empty_translation "$line"; then
                    print_verbose "Skipping finished translation at line $line_number"
                    echo "$line"
                    SKIPPED_COUNT=$((SKIPPED_COUNT + 1))
                else
                    print_info "Translating: \"$current_source\""

                    # Translate the text
                    translated=$(translate_text "$current_source")

                    if [ -n "$translated" ]; then
                        print_success "→ \"$translated\""

                        if [ $DRY_RUN -eq 0 ]; then
                            # Replace the translation line
                            echo "        <translation>$translated</translation>"
                            TRANSLATED_COUNT=$((TRANSLATED_COUNT + 1))
                        else
                            echo "$line"
                        fi
                    else
                        print_warning "Translation failed for: \"$current_source\""
                        echo "$line"
                        FAILED_COUNT=$((FAILED_COUNT + 1))
                    fi

                    echo ""
                fi
            else
                echo "$line"
            fi
        else
            echo "$line"
        fi

        # Check if we're leaving a message block
        if echo "$line" | grep -q '</message>'; then
            in_message=0
            current_source=""
        fi

    done < "$TS_FILE" > "$temp_file"

    # Replace original file if not in dry-run mode
    if [ $DRY_RUN -eq 0 ]; then
        mv "$temp_file" "$TS_FILE"
        print_success "Translation file updated: $TS_FILE"
    else
        rm "$temp_file"
        print_info "Dry-run mode: No files were modified"
    fi
}

# Show statistics
show_statistics() {
    echo ""
    echo "=========================================="
    echo "Translation Statistics"
    echo "=========================================="
    echo ""
    echo "Total entries found:    $TOTAL_ENTRIES"
    echo "Successfully translated: $TRANSLATED_COUNT"
    echo "Skipped (already done): $SKIPPED_COUNT"
    echo "Failed to translate:    $FAILED_COUNT"
    echo ""

    if [ $TRANSLATED_COUNT -gt 0 ]; then
        local percentage=$((TRANSLATED_COUNT * 100 / TOTAL_ENTRIES))
        print_success "Translation progress: $percentage%"
    fi
}

# Main function
main() {
    echo "=========================================="
    echo "Qt Translation Auto-Translator"
    echo "=========================================="
    echo ""

    if [ $DRY_RUN -eq 1 ]; then
        print_warning "DRY-RUN MODE: No files will be modified"
        echo ""
    fi

    print_info "Source language: $SOURCE_LANG"
    print_info "Target language: $TARGET_LANG"
    print_info "Force re-translate: $([ $FORCE -eq 1 ] && echo 'Yes' || echo 'No')"
    echo ""

    # Check dependencies
    check_dependencies

    # Validate files
    validate_ts_file

    # Process translation file
    process_ts_file

    # Show statistics
    show_statistics

    echo "=========================================="

    if [ $DRY_RUN -eq 0 ]; then
        echo ""
        echo "Next steps:"
        echo "1. Review the translations in: $TS_FILE"
        echo "2. Edit manually if needed: linguist $TS_FILE"
        echo "3. Rebuild the project: ./scripts/build_debug.sh"
        echo "4. Test the translations: LANG=zh_CN.UTF-8 ./bin/debug/qcad"
    else
        echo ""
        echo "To actually perform the translations, run without --dry-run"
    fi
}

# Run main function
main

exit 0
