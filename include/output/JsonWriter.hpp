#pragma once

#include "model/MediaFiles.hpp"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

class JsonWriter {
public:
    bool writeToFile(const std::filesystem::path& outputPath
        , const MediaFiles& mediaFiles) const;

private:
    static std::string escapeJsonString(const std::string& value);

    static void writeJsonArray(std::ofstream& file, const std::string& name
        , const std::vector<std::string>& values, bool isLast);
};