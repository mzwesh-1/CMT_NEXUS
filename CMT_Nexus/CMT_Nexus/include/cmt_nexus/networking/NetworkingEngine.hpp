#pragma once
#include "cmt_nexus/core/Module.hpp"
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace cmt::networking {

struct HttpRequest {
    std::string method{"GET"};
    std::string url;
    std::unordered_map<std::string, std::string> headers;
    std::string body;
};
struct HttpResponse {
    int statusCode{0};
    std::string body;
    std::unordered_map<std::string, std::string> headers;
};

using HttpCallback = std::function<void(const HttpResponse&)>;
using WsMessageCallback = std::function<void(const std::string& message)>;

class IHttpBackend {
public:
    virtual ~IHttpBackend() = default;
    virtual cmt::core::Status send(const HttpRequest& req, HttpCallback cb) = 0;
};
class IWebSocketBackend {
public:
    virtual ~IWebSocketBackend() = default;
    virtual cmt::core::Status connect(const std::string& url, WsMessageCallback onMsg) = 0;
    virtual cmt::core::Status send(const std::string& message) = 0;
    virtual cmt::core::Status disconnect() = 0;
};

class NetworkingEngine final : public cmt::core::IModule {
public:
    NetworkingEngine();
    ~NetworkingEngine() override;
    std::string_view name() const noexcept override { return "networking_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    void setHttpBackend(std::shared_ptr<IHttpBackend> backend);
    void setWsBackend(std::shared_ptr<IWebSocketBackend> backend);
    cmt::core::Status httpRequest(const HttpRequest& req, HttpCallback cb);
    cmt::core::Status wsConnect(const std::string& url, WsMessageCallback onMsg);
    cmt::core::Status wsSend(const std::string& message);

private:
    std::shared_ptr<IHttpBackend> http_;
    std::shared_ptr<IWebSocketBackend> ws_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};
} // namespace cmt::networking
