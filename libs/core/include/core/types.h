#pragma once

#include <string>
#include <vector>

namespace core {

struct ProjectInfo {
    std::string name;
    std::string version;
    std::string description;
};

using StringList = std::vector<std::string>;

}  // namespace core
