#include "core/core.h"

#include <fmt/core.h>

namespace core {

const ProjectInfo& get_project_info() {
    static const ProjectInfo info{PROJECT_NAME, PROJECT_VERSION, PROJECT_DESCRIPTION};
    return info;
}

std::string greet(const std::string& name) {
    return fmt::format("Hello, {}! Welcome to {}.", name, PROJECT_NAME);
}

std::string get_version() { return PROJECT_VERSION; }

}  // namespace core
