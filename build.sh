#!/bin/bash
set -e # Stop the script if something fails

# debug by default
TARGETS=("${@:-debug}")

setup_and_compile() {
  local dir="$1"
  shift

  if [ -d "$dir" ]; then
    meson setup "$dir" --reconfigure "$@"
  else
    meson setup "$dir" "$@"
  fi
  meson compile -C "$dir"
}

build_debug()  { setup_and_compile build --buildtype=debug; }
build_modern() { setup_and_compile build_modern --buildtype=release -Dc_args="-march=x86-64-v3"; }
build_legacy() { setup_and_compile build_legacy --buildtype=release -Dc_args="-march=x86-64"; }
build_sanitizer() { setup_and_compile build_sanitizer --buildtype=debug -Db_sanitize=address,undefined; }

for target in "${TARGETS[@]}"; do
  case "$target" in
    debug)         build_debug ;;
    modern)        build_modern ;;
    legacy)        build_legacy ;;
    san|sanitizer) build_sanitizer ;;
    all)
      build_debug
      build_modern
      build_legacy
      build_sanitizer
      ;;
    clean)
      rm -rf build build_modern build_legacy build_sanitizer
      echo "Build folders removed."
      ;;
    *)
      echo "Use: $0 [debug|modern|legacy|san|all|clean] ..."
      exit 1
      ;;
  esac
done
