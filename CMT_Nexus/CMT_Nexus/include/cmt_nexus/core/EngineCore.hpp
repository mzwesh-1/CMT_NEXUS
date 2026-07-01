#pragma once
//
// CMT_Nexus :: core/EngineCore.hpp
//
// EngineCore is a thin, optional composition root. Applications are not
// required to use it — every module is independently constructible and
// usable on its own (e.g. `cmt::language::LanguageEngine lang;`). EngineCore
// exists purely as a convenience for apps that want a single owner for
// the EventBus + a typed module registry + uniform init/start/stop.
//
// It deliberately knows nothing about what a "SpeechEngine" or
// "TranslationEngine" is — it stores opaque IModule pointers.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/EventBus.hpp"

#include <memory>
#include <mutex>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace cmt::core {

class EngineCore {
public:
    EngineCore() = default;
    EngineCore(const EngineCore&) = delete;
    EngineCore& operator=(const EngineCore&) = delete;

    EventBus& events() noexcept { return bus_; }
    const EventBus& events() const noexcept { return bus_; }

    // Registers an already-constructed module under its own type, taking
    // ownership. Returns a non-owning pointer for convenience.
    template <typename ModuleT, typename... Args>
    ModuleT* registerModule(Args&&... args) {
        static_assert(std::is_base_of_v<IModule, ModuleT>,
                      "ModuleT must implement cmt::core::IModule");
        auto mod = std::make_unique<ModuleT>(std::forward<Args>(args)...);
        ModuleT* raw = mod.get();

        std::lock_guard lock(mutex_);
        modules_by_type_[std::type_index(typeid(ModuleT))] = std::move(mod);
        order_.push_back(std::type_index(typeid(ModuleT)));
        return raw;
    }

    template <typename ModuleT>
    ModuleT* get() noexcept {
        std::lock_guard lock(mutex_);
        auto it = modules_by_type_.find(std::type_index(typeid(ModuleT)));
        if (it == modules_by_type_.end()) return nullptr;
        return static_cast<ModuleT*>(it->second.get());
    }

    // Initializes every registered module in registration order. Stops at
    // (and returns) the first failure so partially-initialized engines
    // never silently appear "ready".
    Status initializeAll() {
        std::lock_guard lock(mutex_);
        for (auto& key : order_) {
            Status s = modules_by_type_[key]->initialize();
            if (!s) return s;
        }
        return Status::success();
    }

    Status startAll() {
        std::lock_guard lock(mutex_);
        for (auto& key : order_) {
            Status s = modules_by_type_[key]->start();
            if (!s) return s;
        }
        return Status::success();
    }

    Status stopAll() {
        std::lock_guard lock(mutex_);
        // Stop in reverse registration order (last-started, first-stopped).
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) {
            modules_by_type_[*it]->stop();
        }
        return Status::success();
    }

private:
    mutable std::mutex mutex_;
    EventBus bus_;
    std::unordered_map<std::type_index, std::unique_ptr<IModule>> modules_by_type_;
    std::vector<std::type_index> order_;
};

} // namespace cmt::core
