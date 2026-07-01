#pragma once
#include "cmt_nexus/core/Module.hpp"
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace cmt::vision {

struct BoundingBox { float x, y, w, h; };
struct DetectedObject { std::string label; float confidence; BoundingBox box; };
struct OcrResult { std::string text; float confidence; BoundingBox box; };

class IVisionBackend {
public:
    virtual ~IVisionBackend() = default;
    virtual std::vector<OcrResult> ocr(const std::vector<std::uint8_t>& imageRgb,
                                        int width, int height) const = 0;
    virtual std::vector<DetectedObject> detect(const std::vector<std::uint8_t>& imageRgb,
                                                int width, int height) const = 0;
};

class VisionEngine final : public cmt::core::IModule {
public:
    VisionEngine();
    ~VisionEngine() override;
    std::string_view name() const noexcept override { return "vision_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    void setBackend(std::shared_ptr<IVisionBackend> backend);
    std::vector<OcrResult> ocr(const std::vector<std::uint8_t>& rgb, int w, int h) const;
    std::vector<DetectedObject> detect(const std::vector<std::uint8_t>& rgb, int w, int h) const;

private:
    std::shared_ptr<IVisionBackend> backend_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};
} // namespace cmt::vision
