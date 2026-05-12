#ifndef _DIRECTORY_SCANNER_HPP_
#define _DIRECTORY_SCANNER_HPP_

#include "FileClassifier.hpp"
#include "MediaFiles.hpp"

#include <filesystem>

class DirectoryScanner
{
public:
    explicit DirectoryScanner(FileClassifier classifier);

    MediaFiles scan(const std::filesystem::path& dir);

private:
    void processEntry(const std::filesystem::directory_entry& entry);

private:
    FileClassifier classifier_;
    std::filesystem::path curDirectory_;
    MediaFiles mediaFiles_;
};

#endif