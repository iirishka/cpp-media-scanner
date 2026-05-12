#include "MediaFiles.hpp"

void MediaFiles::addAudio(const std::string& path)
{
    audio_.push_back(path);
}

void MediaFiles::addVideo(const std::string& path)
{
    video_.push_back(path);
}


void MediaFiles::addImage(const std::string& path)
{
    images_.push_back(path);
}

const std::vector<std::string>& MediaFiles::getAudio() const
{
    return audio_;
}

const std::vector<std::string>& MediaFiles::getVideo() const
{
    return video_;
}

const std::vector<std::string>& MediaFiles::getImages() const
{
    return images_;
}