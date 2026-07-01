#include "cmt_nexus/voice/VoiceEngine.hpp"
#include <stdexcept>
#include <vector>

namespace cmt::voice {
using cmt::core::Status;

struct VoiceEngine::Impl {
    std::vector<std::shared_ptr<IVoiceBackend>> backends;
};

VoiceEngine::VoiceEngine() : impl_(std::make_unique<Impl>()) {}
VoiceEngine::~VoiceEngine() = default;

Status VoiceEngine::initialize() {
    state_ = cmt::core::ModuleState::Initialized;
    return Status::success();
}
void VoiceEngine::registerBackend(std::shared_ptr<IVoiceBackend> b) {
    impl_->backends.push_back(std::move(b));
}
std::vector<cmt::core::Language> VoiceEngine::supportedLanguages() const {
    std::vector<cmt::core::Language> langs;
    for (auto& b : impl_->backends)
        for (int i = 1; i <= 11; ++i)
            if (b->supportsLanguage(static_cast<cmt::core::Language>(i)))
                langs.push_back(static_cast<cmt::core::Language>(i));
    return langs;
}
Status VoiceEngine::speak(const SynthesisRequest& req, SpeakCallback onAudio) {
    for (auto& b : impl_->backends)
        if (b->supportsLanguage(req.language))
            return b->synthesize(req, onAudio);
    return Status::error("No voice backend supports language: " +
                          std::string(cmt::core::toString(req.language)));
}
} // namespace cmt::voice
