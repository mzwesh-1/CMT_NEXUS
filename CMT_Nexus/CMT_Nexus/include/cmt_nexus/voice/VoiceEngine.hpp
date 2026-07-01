#pragma once
#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/Types.hpp"
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace cmt::voice {

struct SynthesisRequest {
    std::string text;
    cmt::core::Language language{cmt::core::Language::English};
    float rate{1.0f};   // 0.5 = half speed, 2.0 = double speed
    float pitch{1.0f};
    bool offline{true}; // prefer offline synth if available
};

struct AudioBuffer {
    std::vector<std::int16_t> samples;
    std::uint32_t sampleRateHz{22050};
};

using SpeakCallback = std::function<void(const AudioBuffer&)>;

class IVoiceBackend {
public:
    virtual ~IVoiceBackend() = default;
    virtual cmt::core::Status synthesize(const SynthesisRequest& req,
                                          const SpeakCallback& cb) const = 0;
    virtual bool supportsLanguage(cmt::core::Language lang) const = 0;
};

class VoiceEngine final : public cmt::core::IModule {
public:
    VoiceEngine();
    ~VoiceEngine() override;
    std::string_view name() const noexcept override { return "voice_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    cmt::core::Status speak(const SynthesisRequest& req, SpeakCallback onAudio);
    void registerBackend(std::shared_ptr<IVoiceBackend> backend);
    std::vector<cmt::core::Language> supportedLanguages() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};
} // namespace cmt::voice
