#include "HttpOutputStrategy.hpp"

#include <stdexcept>

HttpOutputStrategy::HttpOutputStrategy(int port)
{
    currentJson_ = serializer_.serialize(MediaFiles{});

    configureRoutes();

    if (!server_.bind_to_port("127.0.0.1", port))
        throw std::runtime_error("Cannot bind HTTP server to port");

    serverThread_ = std::thread([this]() { server_.listen_after_bind();});
}

HttpOutputStrategy::~HttpOutputStrategy()
{
    server_.stop();

    if (serverThread_.joinable())
        serverThread_.join();
}

void HttpOutputStrategy::publish(const MediaFiles& mf)
{
    std::lock_guard<std::mutex> lock(jsonMutex_);
    currentJson_ = serializer_.serialize(mf);
}

void HttpOutputStrategy::configureRoutes()
{
    server_.Get("/media_files",
        [this](const httplib::Request&, httplib::Response& response)
        {
            std::lock_guard<std::mutex> lock(jsonMutex_);
            response.set_content(currentJson_, "application/json");
        }
    );
}