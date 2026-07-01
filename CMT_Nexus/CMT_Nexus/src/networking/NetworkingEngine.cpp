#include "cmt_nexus/networking/NetworkingEngine.hpp"

namespace cmt::networking {
NetworkingEngine::NetworkingEngine() = default;
NetworkingEngine::~NetworkingEngine() = default;
cmt::core::Status NetworkingEngine::initialize() {
    state_ = cmt::core::ModuleState::Initialized;
    return cmt::core::Status::success();
}
void NetworkingEngine::setHttpBackend(std::shared_ptr<IHttpBackend> b) { http_ = std::move(b); }
void NetworkingEngine::setWsBackend(std::shared_ptr<IWebSocketBackend> b) { ws_ = std::move(b); }
cmt::core::Status NetworkingEngine::httpRequest(const HttpRequest& req, HttpCallback cb) {
    if (!http_) return cmt::core::Status::error("No HTTP backend set");
    return http_->send(req, std::move(cb));
}
cmt::core::Status NetworkingEngine::wsConnect(const std::string& url, WsMessageCallback cb) {
    if (!ws_) return cmt::core::Status::error("No WebSocket backend set");
    return ws_->connect(url, std::move(cb));
}
cmt::core::Status NetworkingEngine::wsSend(const std::string& msg) {
    if (!ws_) return cmt::core::Status::error("No WebSocket backend set");
    return ws_->send(msg);
}
} // namespace cmt::networking
