#pragma once
//
// CMT_Nexus :: speech/SpeechEngine.hpp
//
// Microphone input, audio streaming, voice activity detection, noise
// reduction, and preprocessing. Audio I/O is inherently platform-specific
// (WASAPI/CoreAudio/ALSA/embedded DSPs), so SpeechEngine defines a clean,
// platform-neutral interface and delegates actual capture to a pluggable
// IAudioBackend. This is what lets the *same* engine target desktop,
// robotics, and automotive head units: only the backend changes.
//

#include "cmt_nexus/core/Module.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace cmt::speech {

struct AudioFormat {
    std::uint32_t sampleRateHz{16000};
    std::uint16_t channels{1};
    std::uint16_t bitsPerSample{16};
};

// A single chunk of PCM audio plus metadata, the unit moved through the
// streaming pipeline (capture -> VAD -> noise reduction -> consumer).
struct AudioChunk {
    std::vector<std::int16_t> samples;
    AudioFormat format;
    std::uint64_t timestampUs{0};
};

using AudioCallback = std::function<void(const AudioChunk&)>;

// Platform/hardware-specific capture backend. Desktop builds ship a
// default backend (PortAudio/WASAPI/etc, wired up at the application
// layer); embedded/automotive targets supply their own DSP/driver-backed
// implementation. SpeechEngine never assumes which one is in use.
class IAudioBackend {
public:
    virtual ~IAudioBackend() = default;
    virtual cmt::core::Status open(const AudioFormat& format) = 0;
    virtual cmt::core::Status close() = 0;
    virtual cmt::core::Status startCapture(AudioCallback onChunk) = 0;
    virtual cmt::core::Status stopCapture() = 0;
};

struct VadResult {
    bool isSpeech{false};
    float energy{0.0f};
};

class SpeechEngine final : public cmt::core::IModule {
public:
    SpeechEngine();
    ~SpeechEngine() override;

    std::string_view name() const noexcept override { return "speech_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::Status start() override;
    cmt::core::Status stop() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    // Inject the platform-specific capture backend. Required before
    // start(); SpeechEngine ships no backend of its own so the core
    // engine stays free of platform/audio-library dependencies.
    void setBackend(std::shared_ptr<IAudioBackend> backend);

    // Stateless, dependency-free building blocks usable independently of
    // live capture (e.g. fed from a file or network stream instead):
    VadResult detectVoiceActivity(const AudioChunk& chunk, float energyThreshold = 500.0f) const;
    AudioChunk reduceNoise(const AudioChunk& chunk) const; // simple spectral-floor style gate

    // Register a downstream consumer of pre-processed, VAD-gated audio.
    void onSpeechChunk(AudioCallback callback);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::speech
