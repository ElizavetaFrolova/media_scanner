#include "output/JsonWriter.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace fs = std::filesystem;

namespace {

class TemporaryDirectory {
public:
    explicit TemporaryDirectory(const fs::path& path): directoryPath(path) {
        fs::remove_all(directoryPath);
        fs::create_directories(directoryPath);
    }

    ~TemporaryDirectory() {
        fs::remove_all(directoryPath);
    }

    const fs::path& path() const {
        return directoryPath;
    }

private:
    fs::path directoryPath;
};

std::string readTextFile(const fs::path& path) {
    std::ifstream file(path);
    std::ostringstream buffer;

    buffer << file.rdbuf();

    return buffer.str();
}

} // namespace

TEST(JsonWriterTests, WritesMediaFilesToJsonFile) {
    TemporaryDirectory tempDirectory(
        fs::temp_directory_path() / "json_writer_test_directory"
    );

    const fs::path outputPath = tempDirectory.path() / ".media_files";

    MediaFiles mediaFiles;
    mediaFiles.audio = {"Music/song.mp3","Music/sound.wav"};
    mediaFiles.video = {"Videos/movie.mp4"};
    mediaFiles.images = {"Pictures/photo.png"};

    JsonWriter writer;

    ASSERT_TRUE(writer.writeToFile(outputPath, mediaFiles));
    ASSERT_TRUE(fs::exists(outputPath));

    const std::string expected =
        "{\n"
        "  \"audio\": [\n"
        "    \"Music/song.mp3\",\n"
        "    \"Music/sound.wav\"\n"
        "  ],\n"
        "  \"video\": [\n"
        "    \"Videos/movie.mp4\"\n"
        "  ],\n"
        "  \"images\": [\n"
        "    \"Pictures/photo.png\"\n"
        "  ]\n"
        "}\n";

    EXPECT_EQ(readTextFile(outputPath), expected);

    fs::path tempPath = outputPath;
    tempPath += ".tmp";

    EXPECT_FALSE(fs::exists(tempPath));
}

TEST(JsonWriterTests, EscapesSpecialCharactersInFileNames) {
    TemporaryDirectory tempDirectory(
        fs::temp_directory_path() / "json_writer_escape_test_directory"
    );

    const fs::path outputPath = tempDirectory.path() / ".media_files";

    MediaFiles mediaFiles;
    mediaFiles.audio = {"Music/song\"name.mp3"};
    mediaFiles.video = {"Videos/movie\\name.mp4"};
    mediaFiles.images = {"Pictures/photo\nname.png", "Pictures/photo\tname.jpeg"};

    JsonWriter writer;

    ASSERT_TRUE(writer.writeToFile(outputPath, mediaFiles));
    ASSERT_TRUE(fs::exists(outputPath));

    const std::string expected =
        "{\n"
        "  \"audio\": [\n"
        "    \"Music/song\\\"name.mp3\"\n"
        "  ],\n"
        "  \"video\": [\n"
        "    \"Videos/movie\\\\name.mp4\"\n"
        "  ],\n"
        "  \"images\": [\n"
        "    \"Pictures/photo\\nname.png\",\n"
        "    \"Pictures/photo\\tname.jpeg\"\n"
        "  ]\n"
        "}\n";

    EXPECT_EQ(readTextFile(outputPath), expected);
}