#include "Application.hpp"
#include "DirectoryScanner.hpp"
#include "FileClassifier.hpp"
#include "HttpOutputStrategy.hpp"
#include "IOutputStrategy.hpp"
#include "JsonFileOutputStrategy.hpp"
#include "ProgramOptions.hpp"

#include <exception>
#include <iostream>
#include <memory>

int main(int argc, char* argv[])
{
    try
    {
        ProgramOptions options = parseProgramOptions(argc, argv);

        FileClassifier classifier;
        DirectoryScanner scanner(classifier);

        std::unique_ptr<IOutputStrategy> outputStrategy;

        if (options.outputMode == OutputMode::Http)
            outputStrategy = std::make_unique<HttpOutputStrategy>(1234);
        else
            outputStrategy = std::make_unique<JsonFileOutputStrategy>(options.outputPath);

        Application application(scanner, std::move(outputStrategy));

        return application.run(options.scanPath, options.interval);
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Error: " << exception.what() << std::endl;
        return 1;
    }
}