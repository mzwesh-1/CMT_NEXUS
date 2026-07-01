#include "cmt_nexus/ai/AIEngine.hpp"
#include <mutex>
#include <unordered_map>

namespace cmt::ai {
using cmt::core::Status;

struct AIEngine::Impl {
    std::mutex mx;
    std::unordered_map<std::string, std::shared_ptr<IModelRuntime>> models;
};

AIEngine::AIEngine() : impl_(std::make_unique<Impl>()) {}
AIEngine::~AIEngine() = default;

Status AIEngine::initialize() {
    state_ = cmt::core::ModuleState::Initialized;
    return Status::success();
}
Status AIEngine::loadModel(const ModelConfig& cfg, std::shared_ptr<IModelRuntime> rt) {
    if (auto s = rt->load(cfg); !s) return s;
    std::lock_guard lock(impl_->mx);
    impl_->models[cfg.modelId] = std::move(rt);
    return Status::success();
}
Status AIEngine::runInference(const std::string& id, const std::vector<float>& in, InferenceCallback cb) {
    std::shared_ptr<IModelRuntime> rt;
    { std::lock_guard lock(impl_->mx); auto it = impl_->models.find(id);
      if (it == impl_->models.end()) return Status::error("Model not loaded: " + id);
      rt = it->second; }
    return rt->infer(in, std::move(cb));
}
Status AIEngine::runText(const std::string& id, const std::string& prompt, InferenceCallback cb) {
    std::shared_ptr<IModelRuntime> rt;
    { std::lock_guard lock(impl_->mx); auto it = impl_->models.find(id);
      if (it == impl_->models.end()) return Status::error("Model not loaded: " + id);
      rt = it->second; }
    return rt->inferText(prompt, std::move(cb));
}
void AIEngine::unloadModel(const std::string& id) {
    std::lock_guard lock(impl_->mx);
    auto it = impl_->models.find(id);
    if (it != impl_->models.end()) { it->second->unload(); impl_->models.erase(it); }
}
} // namespace cmt::ai
