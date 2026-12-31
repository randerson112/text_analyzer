#pragma once

#include <filesystem>

namespace fs = std::filesystem;

struct Arguments {
    fs::path directory;
    int n;
};

Arguments parseArgs(int argc, char* argv[]);