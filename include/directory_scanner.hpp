#pragma once

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;
using FileList = std::vector<std::filesystem::path>;

FileList scanDirectory(const fs::path& path);