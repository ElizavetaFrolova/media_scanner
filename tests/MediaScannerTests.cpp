#include "scanner/MediaScanner.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

TEST(MediaScannerTests, FindsMediaFilesInDirectoryAndSubdirectories) {
    const fs::path testDirectory =
        fs::temp_directory_path() / "media_scanner_test_directory";

    fs::remove_all(testDirectory);

    fs::create_directories(testDirectory / "Music");
    fs::create_directories(testDirectory / "Pictures" / "Old");
    fs::create_directories(testDirectory / "Videos");

    std::ofstream(testDirectory / "Music" / "song.mp3").close();
    std::ofstream(testDirectory / "Music" / "sound.wav").close();
    std::ofstream(testDirectory / "Pictures" / "photo.png").close();
    std::ofstream(testDirectory / "Pictures" / "Old" / "old_photo.jpeg").close();
    std::ofstream(testDirectory / "Videos" / "movie.mp4").close();
    std::ofstream(testDirectory / "document.txt").close();

    MediaScanner scanner;
    MediaFiles result = scanner.scan(testDirectory);

    EXPECT_EQ(result.audio.size(), 2);
    EXPECT_EQ(result.video.size(), 1);
    EXPECT_EQ(result.images.size(), 2);

    EXPECT_EQ(result.audio[0], "Music/song.mp3");
    EXPECT_EQ(result.audio[1], "Music/sound.wav");

    EXPECT_EQ(result.video[0], "Videos/movie.mp4");

    EXPECT_EQ(result.images[0], "Pictures/Old/old_photo.jpeg");
    EXPECT_EQ(result.images[1], "Pictures/photo.png");

    fs::remove_all(testDirectory);
}