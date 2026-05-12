#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "DirectoryScanner.hpp"
#include "IOutputStrategy.hpp"

#include <chrono>
#include <filesystem>
#include <memory>

class Application
{
public:
    Application(DirectoryScanner scanner, std::unique_ptr<IOutputStrategy> outputStrategy);

    int run(const std::filesystem::path& path, std::chrono::seconds interval);

private:
    DirectoryScanner scanner_;
    std::unique_ptr<IOutputStrategy> outputStrategy_;
};

#endif