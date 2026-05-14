#pragma once

#include <string>

class ExtensionClassifier {
    
public:
    static bool isAudio(const std::string& extension);
    static bool isVideo(const std::string& extension);
    static bool isImage(const std::string& extension);

private:
    static std::string toLower(std::string value);
};