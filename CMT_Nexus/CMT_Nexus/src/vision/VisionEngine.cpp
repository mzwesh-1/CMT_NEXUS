#include "cmt_nexus/vision/VisionEngine.hpp"

namespace cmt::vision {
VisionEngine::VisionEngine() = default;
VisionEngine::~VisionEngine() = default;
cmt::core::Status VisionEngine::initialize() {
    state_ = cmt::core::ModuleState::Initialized;
    return cmt::core::Status::success();
}
void VisionEngine::setBackend(std::shared_ptr<IVisionBackend> b) { backend_ = std::move(b); }
std::vector<OcrResult> VisionEngine::ocr(const std::vector<std::uint8_t>& rgb, int w, int h) const {
    if (!backend_) return {};
    return backend_->ocr(rgb, w, h);
}
std::vector<DetectedObject> VisionEngine::detect(const std::vector<std::uint8_t>& rgb, int w, int h) const {
    if (!backend_) return {};
    return backend_->detect(rgb, w, h);
}
} // namespace cmt::vision
