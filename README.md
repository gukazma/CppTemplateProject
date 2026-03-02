# CPPTemplateProject

A cross-platform, modular C++ project template demonstrating static libraries, shared/dynamic libraries, multiple applications, and proper CMake install/export for downstream `find_package()` usage.

## Features

- **Modular architecture** — static lib (`core`) + shared lib (`utils`) + multiple apps
- **CMake presets** — Ninja + vcpkg integration with debug/release/CI presets
- **Cross-platform** — Windows, Linux, macOS via GitHub Actions CI/CD
- **Install & export** — `find_package(CPPTemplateProject)` support for downstream projects
- **LSP-ready** — `compile_commands.json` for clangd, `.clang-format`, `.clang-tidy`
- **Testing** — Google Test with CTest integration
- **Packaging** — CPack support with auto-release on tags

## Prerequisites

- CMake 3.21+
- Ninja
- C++17 compiler
- vcpkg (`VCPKG_ROOT` environment variable set)

## Build

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

## Run

```bash
./build/debug/bin/main_app
./build/debug/bin/cli_tool greet World
./build/debug/bin/cli_tool info
./build/debug/bin/cli_tool upper "hello world"
./build/debug/bin/cli_tool version
```

## Install

```bash
cmake --preset release
cmake --build --preset release
cmake --install build/release --prefix /path/to/install
```

## Use in Downstream Projects

```cmake
find_package(CPPTemplateProject CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE CPPTemplateProject::core CPPTemplateProject::utils)
```

## Rename This Template

After forking/cloning, rename the project in one command:

```bash
./scripts/rename_project.sh MyAwesomeProject
cmake --preset debug && cmake --build --preset debug
ctest --preset debug
```

The script updates `CMakeLists.txt`, `vcpkg.json`, `README.md`, `CLAUDE.md`, `LICENSE`, and test assertions. All CMake files already derive names from the `project()` call automatically.

To revert: `./scripts/rename_project.sh CPPTemplateProject`

## Project Structure

```
libs/core/    — Static library (fmt dependency)
libs/utils/   — Shared library (core + nlohmann_json dependencies)
apps/         — main_app and cli_tool executables
tests/        — Google Test suite
cmake/        — CMake modules (warnings, install rules, config template)
```

## License

This is a template project. Apply your preferred license.
