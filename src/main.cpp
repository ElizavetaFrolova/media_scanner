#include "app/ScannerApplication.hpp"

#include <iostream>
#include <exception>
#include <string>

constexpr int DEFAULT_SCAN_INTERVAL_SECONDS = 60;
constexpr int MIN_SCAN_INTERVAL_SECONDS = 5;

int parseScanInterval(int argc, char* argv[]) {
    if (argc < 2) {
        return DEFAULT_SCAN_INTERVAL_SECONDS;
    }

    try {
        int intervalSeconds = std::stoi(argv[1]);

        if (intervalSeconds < MIN_SCAN_INTERVAL_SECONDS) {
            std::cerr << "Scan interval is too small. "
                      << "Minimum value is "
                      << MIN_SCAN_INTERVAL_SECONDS
                      << " seconds.\n";

            return -1;
        }

        return intervalSeconds;
    } catch (const std::exception&) {
        std::cerr << "Invalid scan interval: " << argv[1] << '\n';
        std::cerr << "Usage: " << argv[0] << " [scan_interval_seconds]\n";
        std::cerr << "Example: " << argv[0] << " 30\n";

        return -1;
    }
}

int main(int argc, char* argv[]) {
    const int scanIntervalSeconds = parseScanInterval(argc, argv);

    if (scanIntervalSeconds == -1) {
        return 1;
    }

    ScannerApplication application(scanIntervalSeconds);

    return application.run();
}