#include <iostream>

#include "core/core.h"
#include "utils/utils.h"

int main() {
    std::cout << core::greet("World") << "\n\n";
    std::cout << "Project info (JSON):\n" << utils::project_info_to_json() << "\n";
    return 0;
}
