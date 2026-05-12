cmake_minimum_required(VERSION 3.10)

project(media_scanner)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)
find_package(Threads REQUIRED)

find_library(CPP_HTTPLIB_LIBRARY
    NAMES cpp-httplib
    REQUIRED
)

add_executable(media_scanner
    src/main.cpp
    src/Application.cpp
    src/DirectoryScanner.cpp
    src/FileClassifier.cpp
    src/HttpOutputStrategy.cpp
    src/JsonFileOutputStrategy.cpp
    src/JsonSerializer.cpp
    src/MediaFiles.cpp
    src/ProgramOptions.cpp
)

target_include_directories(media_scanner PRIVATE
    ${CMAKE_SOURCE_DIR}/inc
)

target_link_libraries(media_scanner PRIVATE
    nlohmann_json::nlohmann_json
    ${CPP_HTTPLIB_LIBRARY}
    Threads::Threads
)

add_custom_target(run
    COMMAND ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/media_scanner
    DEPENDS media_scanner
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)