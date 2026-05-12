#ifndef _I_OUTPUT_STRATEGY_HPP_
#define _I_OUTPUT_STRATEGY_HPP_

#include "MediaFiles.hpp"

class IOutputStrategy
{
public:
    virtual ~IOutputStrategy() = default;

    virtual void publish(const MediaFiles& mediaFiles) = 0;
};

#endif