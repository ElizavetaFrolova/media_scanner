add_executable(media_scanner_tests
    ExtensionClassifierTests.cpp
    MediaScannerTests.cpp
    JsonWriterTests.cpp
)

target_link_libraries(media_scanner_tests PRIVATE
    media_scanner_lib
    gtest
    gtest_main
)

target_include_directories(media_scanner_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

add_test(
    NAME media_scanner_tests
    COMMAND media_scanner_tests
)