#pragma once

#include <string>

#include "core/types.h"

namespace core {

/// Returns the project info.
const ProjectInfo& get_project_info();

/// Formats a greeting message.
std::string greet(const std::string& name);

/// Returns the library version string.
std::string get_version();

}  // namespace core
