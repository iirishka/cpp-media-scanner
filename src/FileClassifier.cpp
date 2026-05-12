#include "FileClassifier.hpp"

FileClassifier::FileClassifier()
    : audioExtensions_ { "mp3", "wav", "flac", "ogg", "aac", "m4a" },
    videoExtensions_ { "mp4", "avi", "mkv", "mov", "mpg", "mpeg", "webm" },
    imageExtensions_ { "jpg", "jpeg", "png", "heif", "svg", "bmp", "gif", "webp", "tiff", "raw", "psd", "ico", "avif" }
{}

MediaType FileClassifier::classify(const std::filesystem::path& path) const
{
    std::string extension = toLower(path.extension().string());

    if (!extension.empty() && extension[0] == '.')
        extension = extension.erase(0, 1);

    if (containsExtension(audioExtensions_, extension))
        return MediaType::Audio;

    if (containsExtension(videoExtensions_, extension))
        return MediaType::Video;

    if (containsExtension(imageExtensions_, extension))
        return MediaType::Image;

    return MediaType::Unknown;
}

std::string FileClassifier::toLower(std::string value) const
{
    for (char &ch : value)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return value;
}


bool FileClassifier::containsExtension(const std::unordered_set<std::string>& exts, const std::string& ext) const
{
    return exts.find(ext) != exts.end();
}