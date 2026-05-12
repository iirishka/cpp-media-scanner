#ifndef _PROGRAM_OPTIONS_HPP_
#define _PROGRAM_OPTIONS_HPP_

#include <chrono>
#include <filesystem>

enum class OutputMode
{
    File,
    Http
};

struct ProgramOptions
{
    std::filesystem::path scanPath;
    std::chrono::seconds interval;
    std::filesystem::path outputPath;
    OutputMode outputMode;
};

ProgramOptions parseProgramOptions(int argc, char* argv[]);

#endif