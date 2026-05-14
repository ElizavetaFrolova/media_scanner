#pragma once

#include "model/MediaFiles.hpp"

#include <filesystem>

class MediaScanner {
public:
    MediaFiles scan(const std::filesystem::path& rootPath) const;
};