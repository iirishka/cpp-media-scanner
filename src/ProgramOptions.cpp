#include "ProgramOptions.hpp"

#include <cstdlib>
#include <pwd.h>
#include <stdexcept>
#include <string>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

namespace fs = std::filesystem;
static constexpr int DEFAULT_INTERVAL_SECONDS = 10;

static fs::path getHomeDirectory()
{
    const char* home = std::getenv("HOME");

    if (home != nullptr)
        return fs::path(home);

    passwd* userInfo = getpwuid(getuid());

    if (userInfo != nullptr && userInfo->pw_dir != nullptr)
        return fs::path(userInfo->pw_dir);

    throw std::runtime_error("Cannot determine home directory");
}

static int parsePositiveInteger(const std::string& value)
{
    std::size_t processedChars = 0;
    int result = std::stoi(value, &processedChars);

    if (processedChars != value.size())
        throw std::runtime_error("Interval must be an integer");

    if (result <= 0)
        throw std::runtime_error("Interval must be positive");

    return result;
}

static bool isOption(const std::string& value) { return value.rfind("--", 0) == 0; }

ProgramOptions parseProgramOptions(int argc, char* argv[])
{
    fs::path homeDirectory = getHomeDirectory();

    ProgramOptions options;

    options.interval = std::chrono::seconds(DEFAULT_INTERVAL_SECONDS);
    options.scanPath = homeDirectory;
    options.outputPath = homeDirectory / ".media_files";
    options.outputMode = OutputMode::File;

    std::vector<std::string> args;
    bool httpEnabled = false;
    bool outputPathSpecified = false;

    for (int i = 1; i < argc; ++i)
    {
        std::string argument = argv[i];

        if (argument == "--http")
        {
            httpEnabled = true;
            options.outputMode = OutputMode::Http;
        }
        else if (argument == "--output")
        {
            if (i + 1 >= argc)
                throw std::runtime_error("Missing output path after option --output");

            options.outputPath = argv[++i];
            outputPathSpecified = true;
        }
        else if (isOption(argument))
            throw std::runtime_error("Unknown option: " + argument);
        else
            args.push_back(argument);
    }

    if (args.size() > 2)
        throw std::runtime_error("Usage: ./build/media_scanner [interval_seconds] [scan_path] [--http | --output output_path]");

    if (!args.empty())
        options.interval = std::chrono::seconds(parsePositiveInteger(args[0]));

    if (args.size() >= 2)
        options.scanPath = args[1];

    if (httpEnabled && outputPathSpecified)
        throw std::runtime_error("--http and --output cannot be used together");

    return options;
}