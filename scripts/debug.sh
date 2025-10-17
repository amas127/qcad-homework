#!/bin/env sh
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="${SCRIPT_DIR}/.."

QT_QPA_PLATFORM=xcb "$PROJECT_ROOT/bin/debug/qcad" "$@"
