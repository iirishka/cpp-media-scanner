#ifndef _JSON_FILE_OUTPUT_STRATEGY_HPP_
#define _JSON_FILE_OUTPUT_STRATEGY_HPP_

#include "IOutputStrategy.hpp"
#include "JsonSerializer.hpp"

#include <filesystem>

class JsonFileOutputStrategy : public IOutputStrategy
{
public:
    explicit JsonFileOutputStrategy(std::filesystem::path outputPath);

    void publish(const MediaFiles& mf) override;

private:
    std::filesystem::path outputPath_;
    JsonSerializer serializer_;
};

#endif