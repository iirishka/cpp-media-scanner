#include "JsonSerializer.hpp"

#include <nlohmann/json.hpp>

std::string JsonSerializer::serialize(const MediaFiles& mf) const
{
    nlohmann::ordered_json json;

    json["audio"] = mf.getAudio();
    json["video"] = mf.getVideo();
    json["images"] = mf.getImages();

    return json.dump(4);
}