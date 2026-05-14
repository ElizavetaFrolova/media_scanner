#include "model/ExtensionClassifier.hpp"

#include <algorithm>
#include <cctype>

namespace {

char toLowerChar(unsigned char ch) {
    return static_cast<char>(std::tolower(ch));
}

}

std::string ExtensionClassifier::toLower(std::string value) {
    std::transform(value.begin(), value.end()
    , value.begin(), toLowerChar);

    return value;
}

bool ExtensionClassifier::isAudio(const std::string& extension) {
    const std::string ext = toLower(extension);

    return ext == ".mp3" ||
           ext == ".wav" ||
           ext == ".flac" ||
           ext == ".ogg" ||
           ext == ".aac" ||
           ext == ".m4a";
}

bool ExtensionClassifier::isVideo(const std::string& extension) {
    const std::string ext = toLower(extension);

    return ext == ".mp4" ||
           ext == ".avi" ||
           ext == ".mkv" ||
           ext == ".mov" ||
           ext == ".mpeg" ||
           ext == ".mpg" ||
           ext == ".webm" ||
           ext == ".wmv";
}

bool ExtensionClassifier::isImage(const std::string& extension) {
    const std::string ext = toLower(extension);

    return ext == ".jpg" ||
           ext == ".jpeg" ||
           ext == ".png" ||
           ext == ".gif" ||
           ext == ".bmp" ||
           ext == ".webp" ||
           ext == ".tiff" ||
           ext == ".tif";
}