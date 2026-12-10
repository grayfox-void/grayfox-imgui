# GFIMGUI

> **Warning:** This library is currently in early development (Work in Progress). The API is unstable and subject to breaking changes.

A lightweight Immediate Mode GUI library written in C11 on top of SDL3.

## Features

- Written in pure C11 with minimal external dependencies.
- Hardware-accelerated rendering backend using SDL3.
- Built-in font rasterization via `stb_truetype`.

## Requirements

- A C11-compatible compiler (`gcc` or `clang`).
- [Meson](https://mesonbuild.com) and `ninja`.
- **SDL3** (optional on the host system: if not found, Meson automatically downloads and builds it via `subprojects/sdl3.wrap`).

## Building

You can build the project using the included helper script or directly with Meson:

```bash
# Using the build script (available profiles: debug, modern, legacy, san, all, clean)
./build.sh debug

# Or manually with Meson
meson setup build
meson compile -C build
```

### Running the Demo

```bash
./build/examples/demo
```

### Running Tests

```bash
./build.sh san
meson test -C build-sanitizer --verbose
```

## Project Structure

- `include/` — Public library headers.
- `src/` — Internal implementation.
- `examples/` — SDL3 demo applications.
- `tests/` — Unit tests.
- `subprojects/` — Meson wraps for external dependencies.
- `third_party/` — Bundled single-header third-party libraries.

## Basic Usage

```c
int main(void) {
    return 0;
}
```

## License

This project is licensed under the GNU General Public License v3.0 — see the [LICENSE](LICENSE) file for details.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
