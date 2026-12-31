#include "directory_scanner.hpp"

#include <filesystem>

static bool isTxtFile(const fs::directory_entry& entry) {
    return entry.is_regular_file() && entry.path().extension() == ".txt";
}

FileList scanDirectory(const fs::path& path) {
    FileList files;
    for (const auto& entry : fs::directory_iterator(path)) {
        if (isTxtFile(entry)) {
            files.push_back(entry.path());
        }
    }
    return files;
}