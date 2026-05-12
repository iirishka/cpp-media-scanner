#ifndef _FILE_CLASSIFIER_HPP_
#define _FILE_CLASSIFIER_HPP_

#include <filesystem>
#include <string>
#include <unordered_set>

enum class MediaType
{
    Audio,
    Video,
    Image,
    Unknown
};

class FileClassifier
{
public:
    FileClassifier();
    MediaType classify(const std::filesystem::path& path) const;

private:
    std::string toLower(std::string value) const;
    bool containsExtension(const std::unordered_set<std::string>& exts, const std::string& ext) const;

private:
    std::unordered_set<std::string> audioExtensions_;
    std::unordered_set<std::string> videoExtensions_;
    std::unordered_set<std::string> imageExtensions_;
};

#endif