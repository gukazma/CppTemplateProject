#pragma once

#include <string>

#include "utils/utils_export.h"

namespace utils {

/// Converts a ProjectInfo to a JSON string.
UTILS_EXPORT std::string project_info_to_json();

/// Converts a key-value pair to a JSON string.
UTILS_EXPORT std::string to_json(const std::string& key, const std::string& value);

/// Converts an ASCII string to uppercase (non-ASCII bytes are unchanged).
UTILS_EXPORT std::string to_upper(const std::string& str);

}  // namespace utils
