#include "scanner/MediaScanner.hpp"

#include "model/ExtensionClassifier.hpp"

#include <algorithm>
#include <system_error>

namespace fs = std::filesystem;

MediaFiles MediaScanner::scan(const fs::path& rootPath) const {
    MediaFiles result;

    std::error_code iteratorError;

    fs::recursive_directory_iterator iterator(rootPath
        , fs::directory_options::skip_permission_denied
        , iteratorError);

    const fs::recursive_directory_iterator end;

    if (iteratorError) {
        return result;
    }

    while (iterator != end) {
        const fs::directory_entry& entry = *iterator;

        std::error_code fileError;

        if (entry.is_regular_file(fileError)) {
            const fs::path filePath = entry.path();
            const std::string extension = filePath.extension().string();

            std::error_code relativeError;
            fs::path relativePath = fs::relative(filePath, rootPath, relativeError);

            std::string fileName;

            if (relativeError) {
                fileName = filePath.filename().string();
            } else {
                fileName = relativePath.generic_string();
            }

            if (ExtensionClassifier::isAudio(extension)) {
                result.audio.push_back(fileName);
            } else if (ExtensionClassifier::isVideo(extension)) {
                result.video.push_back(fileName);
            } else if (ExtensionClassifier::isImage(extension)) {
                result.images.push_back(fileName);
            }
        }

        iterator.increment(iteratorError);

        if (iteratorError) {
            iteratorError.clear();
        }
    }

    std::sort(result.audio.begin(), result.audio.end());
    std::sort(result.video.begin(), result.video.end());
    std::sort(result.images.begin(), result.images.end());

    return result;
}