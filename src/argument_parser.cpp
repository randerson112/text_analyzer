#include "argument_parser.hpp"

#include <filesystem>
#include <stdexcept>
#include <format>
#include <system_error>
#include <cstddef>

static bool isDirectory(const std::filesystem::path& path) {
    std::error_code ec;
    return std::filesystem::is_directory(path, ec) && !ec;
}

Arguments parseArgs(int argc, char* argv[]) {
    // Default arguments
    std::filesystem::path path = std::filesystem::current_path();
    int n = 3;

    // Parse directory argument
    if (argc >= 2) {
        if (!isDirectory(argv[1])) {
            throw std::runtime_error(std::format("{} is not a valid directory", argv[1]));
        }
        path = std::filesystem::absolute(argv[1]);
    }

    // Parse integer argument
    if (argc >= 3) {
        try {
            std::size_t pos = 0;
            n = std::stoi(argv[2], &pos);
            if (argv[2][pos] != '\0') {
                throw std::invalid_argument("Trailing characters");
            }
        } catch (const std::exception& e) {
            throw std::runtime_error(std::format("{} is not a valid number", argv[2]));
        }
    }

    return {path, n};
}
