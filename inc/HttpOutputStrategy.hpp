#ifndef _HTTP_OUTPUT_STRATEGY_HPP_
#define _HTTP_OUTPUT_STRATEGY_HPP_

#include "IOutputStrategy.hpp"
#include "JsonSerializer.hpp"

#include <httplib.h>

#include <mutex>
#include <string>
#include <thread>

class HttpOutputStrategy : public IOutputStrategy
{
public:
    explicit HttpOutputStrategy(int port = 1234);
    ~HttpOutputStrategy() override;

    void publish(const MediaFiles& mf) override;

private:
    void configureRoutes();

private:
    JsonSerializer serializer_;
    httplib::Server server_;

    std::mutex jsonMutex_;
    std::string currentJson_;

    std::thread serverThread_;
};

#endif