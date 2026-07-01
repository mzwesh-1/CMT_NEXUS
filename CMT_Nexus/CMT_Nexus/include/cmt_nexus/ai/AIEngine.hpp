#pragma once
#include "cmt_nexus/core/Module.hpp"
#include <any>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cmt::ai {

enum class ModelBackend { CPU, GPU, Auto };

struct ModelConfig {
    std::string modelId;
    std::string modelPath;
    ModelBackend backend{ModelBackend::Auto};
    std::size_t maxTokens{512};
};

struct InferenceResult {
    std::vector<float> logits;
    std::string textOutput;  // decoded if model is generative
    float latencyMs{0.0f};
};

using InferenceCallback = std::function<void(const InferenceResult&)>;

class IModelRuntime {
public:
    virtual ~IModelRuntime() = default;
    virtual cmt::core::Status load(const ModelConfig& config) = 0;
    virtual cmt::core::Status infer(const std::vector<float>& input,
                                     InferenceCallback cb) = 0;
    virtual cmt::core::Status inferText(const std::string& prompt,
                                         InferenceCallback cb) = 0;
    virtual void unload() = 0;
    virtual bool isLoaded() const noexcept = 0;
};

class AIEngine final : public cmt::core::IModule {
public:
    AIEngine();
    ~AIEngine() override;
    std::string_view name() const noexcept override { return "ai_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    cmt::core::Status loadModel(const ModelConfig& config,
                                  std::shared_ptr<IModelRuntime> runtime);
    cmt::core::Status runInference(const std::string& modelId,
                                     const std::vector<float>& input,
                                     InferenceCallback cb);
    cmt::core::Status runText(const std::string& modelId,
                               const std::string& prompt,
                               InferenceCallback cb);
    void unloadModel(const std::string& modelId);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};
} // namespace cmt::ai
