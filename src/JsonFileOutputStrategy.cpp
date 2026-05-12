#include "JsonFileOutputStrategy.hpp"

#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

JsonFileOutputStrategy::JsonFileOutputStrategy(fs::path outputPath): outputPath_(std::move(outputPath)) {}

void JsonFileOutputStrategy::publish(const MediaFiles& mf)
{
    fs::path tempPath = outputPath_;
    tempPath += ".tmp";

    std::ofstream file(tempPath);

    if (!file.is_open())
        throw std::runtime_error("Сannot open output file");

    file << serializer_.serialize(mf) << '\n';
    file.close();

    fs::rename(tempPath, outputPath_);
}