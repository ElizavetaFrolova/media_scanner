#include "output/JsonWriter.hpp"

#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

std::string JsonWriter::escapeJsonString(const std::string& value) {
    std::string result;

    for (char ch : value) {
        switch (ch) {
            case '"':
                result += "\\\"";
                break;

            case '\\':
                result += "\\\\";
                break;

            case '\n':
                result += "\\n";
                break;

            case '\r':
                result += "\\r";
                break;

            case '\t':
                result += "\\t";
                break;

            default:
                result += ch;
                break;
        }
    }

    return result;
}

void JsonWriter::writeJsonArray(std::ofstream& file, const std::string& name
    , const std::vector<std::string>& values, bool isLast) {
    file << "  \"" << name << "\": [";

    if (!values.empty()) {
        file << '\n';

        for (std::size_t i = 0; i < values.size(); ++i) {
            file << "    \"" << escapeJsonString(values[i]) << "\"";

            if (i + 1 < values.size()) {
                file << ',';
            }

            file << '\n';
        }

        file << "  ";
    }

    file << "]";

    if (!isLast) {
        file << ",";
    }

    file << '\n';
}

bool JsonWriter::writeToFile(const fs::path& outputPath, const MediaFiles& mediaFiles) const {
    fs::path tempPath = outputPath;
    tempPath += ".tmp";

    std::ofstream file(tempPath);

    if (!file.is_open()) {
        std::cerr << "Failed to open output file: " << tempPath << '\n';
        return false;
    }

    file << "{\n";
    writeJsonArray(file, "audio", mediaFiles.audio, false);
    writeJsonArray(file, "video", mediaFiles.video, false);
    writeJsonArray(file, "images", mediaFiles.images, true);
    file << "}\n";

    file.close();

    std::error_code renameError;
    fs::rename(tempPath, outputPath, renameError);

    if (renameError) {
        std::cerr << "Failed to rename temporary file: "
                  << renameError.message() << '\n';
        return false;
    }

    return true;
}