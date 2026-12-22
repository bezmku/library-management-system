#!/bin/sh
set -eu

PROJECT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DEMO=${1:-linked_queue_demo}

case "$DEMO" in
  linked_queue_demo|singly_linked_list_demo) ;;
  *)
    printf 'Usage: %s [linked_queue_demo|singly_linked_list_demo]\n' "$0" >&2
    exit 2
    ;;
esac

BUILD_DIR="$PROJECT_DIR/build"
cmake -S "$PROJECT_DIR" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --target "$DEMO"
"$BUILD_DIR/$DEMO"