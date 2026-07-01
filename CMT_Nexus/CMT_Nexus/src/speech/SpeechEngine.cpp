#include "cmt_nexus/speech/SpeechEngine.hpp"
#include <cmath>
#include <mutex>
#include <vector>

namespace cmt::speech {
using cmt::core::Status;
using cmt::core::ModuleState;

struct SpeechEngine::Impl {
    std::shared_ptr<IAudioBackend> backend;
    std::vector<AudioCallback> consumers;
    std::mutex consumerMx;
};

SpeechEngine::SpeechEngine() : impl_(std::make_unique<Impl>()) {}
SpeechEngine::~SpeechEngine() = default;

void SpeechEngine::setBackend(std::shared_ptr<IAudioBackend> backend) {
    impl_->backend = std::move(backend);
}
void SpeechEngine::onSpeechChunk(AudioCallback cb) {
    std::lock_guard lock(impl_->consumerMx);
    impl_->consumers.push_back(std::move(cb));
}

Status SpeechEngine::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}
Status SpeechEngine::start() {
    if (!impl_->backend) return Status::error("No audio backend set");
    AudioFormat fmt;
    if (auto s = impl_->backend->open(fmt); !s) return s;
    auto* implPtr = impl_.get();
    auto s = impl_->backend->startCapture([this, implPtr](const AudioChunk& raw) {
        auto vad = detectVoiceActivity(raw);
        if (!vad.isSpeech) return;
        auto clean = reduceNoise(raw);
        std::lock_guard lock(implPtr->consumerMx);
        for (auto& cb : implPtr->consumers) cb(clean);
    });
    if (s) state_ = ModuleState::Running;
    return s;
}
Status SpeechEngine::stop() {
    if (impl_->backend) impl_->backend->stopCapture();
    state_ = ModuleState::Stopped;
    return Status::success();
}

VadResult SpeechEngine::detectVoiceActivity(const AudioChunk& chunk, float threshold) const {
    if (chunk.samples.empty()) return {false, 0.0f};
    double sum = 0.0;
    for (auto s : chunk.samples) sum += static_cast<double>(s) * s;
    float energy = static_cast<float>(std::sqrt(sum / chunk.samples.size()));
    return {energy > threshold, energy};
}

AudioChunk SpeechEngine::reduceNoise(const AudioChunk& chunk) const {
    // Simple spectral-floor gate: attenuate samples below an energy floor.
    AudioChunk out = chunk;
    constexpr std::int16_t floor = 200;
    for (auto& s : out.samples) {
        if (s > -floor && s < floor) s = 0;
    }
    return out;
}
} // namespace cmt::speech
