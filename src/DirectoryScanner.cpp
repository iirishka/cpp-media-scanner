#include "DirectoryScanner.hpp"

#include <system_error>

namespace fs = std::filesystem;


DirectoryScanner::DirectoryScanner(FileClassifier classifier): classifier_(classifier) {}


MediaFiles DirectoryScanner::scan(const fs::path& dir)
{
    curDirectory_ = dir;
    mediaFiles_ = MediaFiles();

    fs::directory_options opt = fs::directory_options::skip_permission_denied;

    std::error_code err;

    fs::recursive_directory_iterator iter(curDirectory_, opt, err);
    fs::recursive_directory_iterator end;

    while (iter != end)
    {
        processEntry(*iter);

        iter.increment(err);

        if (err)
            err.clear();
    }
    return mediaFiles_;
}


void DirectoryScanner::processEntry(const fs::directory_entry& entry)
{
    std::error_code err;

    if (!entry.is_regular_file(err))
        return;

    const fs::path path = entry.path();
    fs::path relPath = fs::relative(path, curDirectory_, err);

    if (err)
        relPath = path.filename();

    std::string strPath = relPath.generic_string();

    switch (classifier_.classify(path))
    {
        case MediaType::Audio:
            mediaFiles_.addAudio(strPath);
            break;

        case MediaType::Video:
            mediaFiles_.addVideo(strPath);
            break;

        case MediaType::Image:
            mediaFiles_.addImage(strPath);
            break;

        case MediaType::Unknown:
            break;
    }
}