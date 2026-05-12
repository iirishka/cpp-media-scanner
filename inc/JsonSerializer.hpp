#ifndef _JSON_SERIALIZER_HPP_
#define _JSON_SERIALIZER_HPP_

#include "MediaFiles.hpp"

#include <string>

class JsonSerializer
{
public:
    std::string serialize(const MediaFiles& mf) const;
};

#endif