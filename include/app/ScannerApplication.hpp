#pragma once

#include <filesystem>

class ScannerApplication {
private:
    int scanIntervalSeconds;

public:
    explicit ScannerApplication(int intervalSeconds);

    int run();

private:
    std::filesystem::path getHomeDirectory() const;


};