#ifndef _MEDIA_FILES_HPP_
#define _MEDIA_FILES_HPP_

#include <string>
#include <vector>

class MediaFiles
{
public:
    void addAudio(const std::string& path);
    void addVideo(const std::string& path);
    void addImage(const std::string& path);

    const std::vector<std::string>& getAudio() const;
    const std::vector<std::string>& getVideo() const;
    const std::vector<std::string>& getImages() const;

private:
    std::vector<std::string> audio_;
    std::vector<std::string> video_;
    std::vector<std::string> images_;
};

#endif