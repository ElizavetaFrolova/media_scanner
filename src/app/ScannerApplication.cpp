#include "app/ScannerApplication.hpp"

#include "model/MediaFiles.hpp"
#include "output/JsonWriter.hpp"
#include "scanner/MediaScanner.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace fs = std::filesystem;

ScannerApplication::ScannerApplication(int intervalSeconds): scanIntervalSeconds(intervalSeconds) {}

fs::path ScannerApplication::getHomeDirectory() const {
    const char* home = std::getenv("HOME");

    if (home == nullptr) {
        throw std::runtime_error("HOME environment variable is not set");
    }

    return fs::path(home);
}

int ScannerApplication::run() {
    fs::path homeDirectory;

    try {
        homeDirectory = getHomeDirectory();
    } catch (const std::exception& exception) {
        std::cerr << exception.what() << '\n';
        return 1;
    }

    const fs::path outputPath = homeDirectory / ".media_files";

    MediaScanner scanner;
    JsonWriter writer;

    std::cout << "Media scanner started\n";
    std::cout << "Scanning directory: " << homeDirectory << '\n';
    std::cout << "Output file: " << outputPath << '\n';
    std::cout << "Scan interval: " << scanIntervalSeconds << " seconds\n";

    while (true) {
        MediaFiles mediaFiles = scanner.scan(homeDirectory);

        if (writer.writeToFile(outputPath, mediaFiles)) {
            std::cout << "Media files updated\n";
        }

        std::this_thread::sleep_for(std::chrono::seconds(scanIntervalSeconds));
    }

    return 0;
}