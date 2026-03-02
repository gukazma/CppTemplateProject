# CPPTemplateProject - AI Assistant Instructions

## Project Overview
Cross-platform modular C++ project template with static/shared libraries, multiple apps, and CMake install/export support.

## Build System
- **CMake 3.21+** with **Ninja** generator
- **vcpkg** for dependency management (fmt, nlohmann-json, gtest)
- Presets: `debug`, `release`, `asan`, `ci-windows`, `ci-linux`, `ci-macos`

## Quick Commands
```bash
cmake --preset debug          # Configure
cmake --build --preset debug  # Build
ctest --preset debug          # Test
./build/debug/bin/main_app    # Run main app (Linux/macOS)
./build/debug/bin/main_app.exe  # Run main app (Windows)
./build/debug/bin/cli_tool    # Run CLI tool
```

### Sanitizer Build (catch memory bugs)
```bash
cmake --preset asan
cmake --build --preset asan
ctest --preset asan
```
Use this after writing new C++ code to detect use-after-free, buffer overflows, and undefined behavior. On Windows/MSVC only AddressSanitizer is available; on GCC/Clang both ASan and UBSan are enabled.

## Architecture
- `libs/core/` — Static library (depends on fmt)
- `libs/utils/` — Shared/DLL library (depends on core + nlohmann_json)
- `apps/main_app/` — Demo application
- `apps/cli_tool/` — CLI utility
- `tests/` — Google Test suite

## Key Conventions
- C++17 standard, no extensions
- Namespaced aliases: `<ProjectName>::core`, `<ProjectName>::utils` (derived from `project()` in root CMakeLists.txt)
- Public headers in `include/<lib>/` directories
- Shared library exports via `generate_export_header()` — use `UTILS_EXPORT` macro
- `compile_commands.json` generated in build dir for clangd LSP

## Adding a New Library
1. Create `libs/<name>/CMakeLists.txt`, `include/<name>/`, `src/`
2. Add `add_subdirectory(<name>)` to `libs/CMakeLists.txt`
3. Add target to `install(TARGETS ...)` in `cmake/InstallRules.cmake`
4. If shared: use `generate_export_header()` and export macros

## Adding a New App
1. Create `apps/<name>/CMakeLists.txt` and `main.cpp`
2. Add `add_subdirectory(<name>)` to `apps/CMakeLists.txt`

## Adding a vcpkg Dependency
1. Add `"<pkg>"` to `vcpkg.json` → `dependencies` array
2. In the consuming CMakeLists.txt:
   ```cmake
   find_package(<pkg> CONFIG REQUIRED)
   target_link_libraries(<target> PRIVATE <pkg>::<pkg>)
   ```
3. Re-run `cmake --preset debug` (vcpkg auto-installs new packages)

## Adding a Test
1. Create `tests/<name>/CMakeLists.txt` and `test_<name>.cpp`
2. Add `add_subdirectory(<name>)` to `tests/CMakeLists.txt`
3. CMakeLists.txt pattern:
   ```cmake
   add_executable(<name> test_<name>.cpp)
   target_link_libraries(<name> PRIVATE ${CMAKE_PROJECT_NAME}::<lib> GTest::gtest_main)
   gtest_discover_tests(<name>)
   ```

## Code Style
- `.clang-format` (Google base, 4-space indent, 100-col limit) and `.clang-tidy` are configured
- Run `clang-format -i <file>` after modifying C++ files to ensure consistent formatting

## Troubleshooting
- **CMake cache stale / weird errors**: `rm -rf build/debug && cmake --preset debug`
- **vcpkg package not found**: check `vcpkg.json` has the package, then re-run configure
- **Windows: "program not found"**: remember to use `.exe` suffix: `./build/debug/bin/main_app.exe`
- **DLL not found on Windows**: executables and DLLs are co-located in `build/<preset>/bin/`

## Startup Check: cclsp MCP Server

**在每次会话启动时**，Claude 应执行 `npm list -g cclsp` 检查 cclsp 是否已安装：
- 如果**未安装**：提醒用户安装 cclsp MCP 服务器，它为 Claude Code 提供 LSP 语义分析能力（查找定义、查找引用、重命名等），远优于纯文本搜索。安装指南见 `docs/cclsp-setup.md`。
- 如果**已安装**：无需提示，正常工作即可。
