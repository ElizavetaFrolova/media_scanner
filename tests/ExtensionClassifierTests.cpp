#include "model/ExtensionClassifier.hpp"

#include <gtest/gtest.h>

TEST(ExtensionClassifierTest, AudioExtensionsAreDetected) {
    EXPECT_TRUE(ExtensionClassifier::isAudio(".mp3"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".wav"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".flac"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".ogg"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".aac"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".m4a"));
}

TEST(ExtensionClassifierTest, VideoExtensionsAreDetected) {
    EXPECT_TRUE(ExtensionClassifier::isVideo(".mp4"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".avi"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".mkv"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".mov"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".mpeg"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".mpg"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".webm"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".wmv"));
}

TEST(ExtensionClassifierTest, ImageExtensionsAreDetected) {
    EXPECT_TRUE(ExtensionClassifier::isImage(".jpg"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".jpeg"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".png"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".gif"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".bmp"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".webp"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".tiff"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".tif"));
}

TEST(ExtensionClassifierTest, UppercaseExtensionsAreDetected) {
    EXPECT_TRUE(ExtensionClassifier::isAudio(".MP3"));
    EXPECT_TRUE(ExtensionClassifier::isAudio(".WaV"));

    EXPECT_TRUE(ExtensionClassifier::isVideo(".MP4"));
    EXPECT_TRUE(ExtensionClassifier::isVideo(".MkV"));

    EXPECT_TRUE(ExtensionClassifier::isImage(".PNG"));
    EXPECT_TRUE(ExtensionClassifier::isImage(".JpEg"));
}

TEST(ExtensionClassifierTest, UnknownExtensionsAreRejected) {
    EXPECT_FALSE(ExtensionClassifier::isAudio(".txt"));
    EXPECT_FALSE(ExtensionClassifier::isVideo(".txt"));
    EXPECT_FALSE(ExtensionClassifier::isImage(".txt"));

    EXPECT_FALSE(ExtensionClassifier::isAudio(".cpp"));
    EXPECT_FALSE(ExtensionClassifier::isVideo(".hpp"));
    EXPECT_FALSE(ExtensionClassifier::isImage(".cmake"));
}

TEST(ExtensionClassifierTest, EmptyExtensionIsRejected) {
    EXPECT_FALSE(ExtensionClassifier::isAudio(""));
    EXPECT_FALSE(ExtensionClassifier::isVideo(""));
    EXPECT_FALSE(ExtensionClassifier::isImage(""));
}

TEST(ExtensionClassifierTest, MediaTypesAreNotMixed) {
    EXPECT_FALSE(ExtensionClassifier::isAudio(".mp4"));
    EXPECT_FALSE(ExtensionClassifier::isAudio(".png"));

    EXPECT_FALSE(ExtensionClassifier::isVideo(".mp3"));
    EXPECT_FALSE(ExtensionClassifier::isVideo(".jpg"));

    EXPECT_FALSE(ExtensionClassifier::isImage(".mp3"));
    EXPECT_FALSE(ExtensionClassifier::isImage(".mp4"));
}