#!/bin/bash
set -e

MODE="${1:-san}"

if [ $# -gt 0 ]; then
  shift
fi

case "$MODE" in
  debug)
    ./build.sh debug
    meson test -C build --verbose "$@"
    ;;
  san|sanitizer)
    ./build.sh san
    meson test -C build-sanitizer --verbose "$@"
    ;;
  valgrind)
    ./build.sh debug
    meson test -C build --verbose --wrap='valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1' "$@"
    ;;
  *)
    echo "Use: $0 [debug|san|valgrind] [test_name ...]"
    exit 1
    ;;
esac
