cmake_minimum_required(VERSION 3.16)

project(MediaScanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(media_scanner_lib
    src/app/ScannerApplication.cpp
    src/model/ExtensionClassifier.cpp
    src/scanner/MediaScanner.cpp
    src/output/JsonWriter.cpp
)

target_include_directories(media_scanner_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(media_scanner
    src/main.cpp
)

target_link_libraries(media_scanner PRIVATE
    media_scanner_lib
)

enable_testing()

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

add_subdirectory(googletest)
add_subdirectory(tests)