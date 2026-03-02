#include "utils/utils.h"

#include <algorithm>
#include <cctype>

#include <nlohmann/json.hpp>

#include "core/core.h"

namespace utils {

std::string project_info_to_json() {
    auto info = core::get_project_info();
    nlohmann::json j;
    j["name"] = info.name;
    j["version"] = info.version;
    j["description"] = info.description;
    return j.dump(2);
}

std::string to_json(const std::string& key, const std::string& value) {
    nlohmann::json j;
    j[key] = value;
    return j.dump();
}

std::string to_upper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return result;
}

}  // namespace utils
