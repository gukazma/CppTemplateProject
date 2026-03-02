#include <iostream>
#include <string>

#include "core/core.h"
#include "utils/utils.h"

void print_usage() {
    std::cout << "Usage: cli_tool <command> [args]\n"
              << "Commands:\n"
              << "  greet <name>    Greet someone\n"
              << "  info            Show project info as JSON\n"
              << "  upper <text>    Convert text to uppercase\n"
              << "  version         Show version\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    std::string command = argv[1];

    if (command == "greet") {
        if (argc < 3) {
            std::cerr << "Error: 'greet' requires a <name> argument\n";
            return 1;
        }
        std::cout << core::greet(argv[2]) << "\n";
    } else if (command == "info") {
        std::cout << utils::project_info_to_json() << "\n";
    } else if (command == "upper") {
        if (argc < 3) {
            std::cerr << "Error: 'upper' requires a <text> argument\n";
            return 1;
        }
        std::cout << utils::to_upper(argv[2]) << "\n";
    } else if (command == "version") {
        std::cout << "cli_tool v" << core::get_version() << "\n";
    } else {
        std::cerr << "Error: unknown command '" << command << "'\n";
        print_usage();
        return 1;
    }

    return 0;
}
