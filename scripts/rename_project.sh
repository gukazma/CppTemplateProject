#!/usr/bin/env bash
#
# rename_project.sh — Rename this template project in one command.
#
# Usage:  ./scripts/rename_project.sh NewProjectName
#
# This replaces "CPPTemplateProject" (and its kebab-case variant) in the
# files that are NOT already driven by CMake's project() name.
# After running this script, the project() call in the root CMakeLists.txt
# becomes the single source of truth for the build system.

set -euo pipefail

if [ $# -ne 1 ]; then
    echo "Usage: $0 <NewProjectName>"
    echo "  Example: $0 MyAwesomeProject"
    exit 1
fi

NEW_NAME="$1"
OLD_NAME="CPPTemplateProject"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

# Validate: must be a valid C++ identifier (letters, digits, underscores; not starting with digit)
if ! echo "$NEW_NAME" | grep -qE '^[A-Za-z_][A-Za-z0-9_]*$'; then
    echo "Error: '$NEW_NAME' is not a valid C++ identifier."
    echo "  Use only letters, digits, and underscores. Must start with a letter or underscore."
    exit 1
fi

# Convert PascalCase to kebab-case lowercase for vcpkg
to_kebab_case() {
    echo "$1" | sed -E 's/([a-z0-9])([A-Z])/\1-\2/g' | tr '[:upper:]' '[:lower:]'
}

OLD_KEBAB="cpp-template-project"
NEW_KEBAB="$(to_kebab_case "$NEW_NAME")"

# Portable sed in-place: macOS needs -i '', GNU sed needs -i
sedi() {
    if sed --version 2>/dev/null | grep -q GNU; then
        sed -i "$@"
    else
        sed -i '' "$@"
    fi
}

echo "Renaming project: $OLD_NAME -> $NEW_NAME"
echo "  kebab-case:     $OLD_KEBAB -> $NEW_KEBAB"
echo ""

# 1. Root CMakeLists.txt — project() line
echo "  CMakeLists.txt"
sedi "s/project($OLD_NAME /project($NEW_NAME /" "$PROJECT_DIR/CMakeLists.txt"

# 2. vcpkg.json — "name" field (kebab-case)
echo "  vcpkg.json"
sedi "s/\"name\": \"$OLD_KEBAB\"/\"name\": \"$NEW_KEBAB\"/" "$PROJECT_DIR/vcpkg.json"

# 3. README.md
echo "  README.md"
sedi "s/$OLD_NAME/$NEW_NAME/g" "$PROJECT_DIR/README.md"

# 4. CLAUDE.md
echo "  CLAUDE.md"
sedi "s/$OLD_NAME/$NEW_NAME/g" "$PROJECT_DIR/CLAUDE.md"

# 5. LICENSE — copyright line
echo "  LICENSE"
sedi "s/$OLD_NAME/$NEW_NAME/g" "$PROJECT_DIR/LICENSE"

# 6. Test files — project name assertions
echo "  tests/core_tests/test_core.cpp"
sedi "s/\"$OLD_NAME\"/\"$NEW_NAME\"/g" "$PROJECT_DIR/tests/core_tests/test_core.cpp"

echo "  tests/utils_tests/test_utils.cpp"
sedi "s/\"$OLD_NAME\"/\"$NEW_NAME\"/g" "$PROJECT_DIR/tests/utils_tests/test_utils.cpp"

# 7. GitHub Actions release workflow — project description in CMakeLists.txt
#    (release.yml artifact glob is already generic *.zip, no change needed)
echo "  .github/workflows/release.yml"
sedi "s/$OLD_NAME/$NEW_NAME/g" "$PROJECT_DIR/.github/workflows/release.yml"

echo ""
echo "Done! Now rebuild:"
echo "  cmake --preset debug"
echo "  cmake --build --preset debug"
echo "  ctest --preset debug"
