#pragma once

#include <filesystem>

struct Arguments {
    std::filesystem::path directory;
    int n;
};

Arguments parseArgs(int argc, char* argv[]);