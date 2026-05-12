#include "Application.hpp"

#include <iostream>
#include <stdexcept>
#include <thread>

Application::Application(DirectoryScanner scanner, std::unique_ptr<IOutputStrategy> outputStrategy):
scanner_(scanner), outputStrategy_(std::move(outputStrategy)) {}

int Application::run(const std::filesystem::path& path, std::chrono::seconds interval)
{
    if (!std::filesystem::exists(path))
        throw std::runtime_error("This scan path doesn't exist");

    if (!std::filesystem::is_directory(path))
        throw std::runtime_error("This scan path isn't a directory");

    while (true)
    {
        MediaFiles mediaFiles = scanner_.scan(path);
        outputStrategy_->publish(mediaFiles);

        std::cout << "Updated media files list" << std::endl;

        std::this_thread::sleep_for(interval);
    }

    return 0;
}