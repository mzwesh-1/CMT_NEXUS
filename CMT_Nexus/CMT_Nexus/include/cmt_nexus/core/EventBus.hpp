#pragma once
//
// CMT_Nexus :: core/EventBus.hpp
//
// Decoupled, thread-safe publish/subscribe channel. This is the ONLY
// sanctioned way for one module to react to another module's output
// (e.g. CodeIntelligence reacting to ProgrammingEngine output, or a
// host application reacting to LanguageEngine detections) without
// creating a compile-time dependency between them.
//
// Design notes:
//  - Header-only, no global singleton: the host application owns an
//    EventBus instance and injects (a reference/shared_ptr to) it into
//    whichever modules need it. This keeps the engine free of global
//    state, per the engineering standards.
//  - Subscriptions are type-erased by event name (string) and payload
//    type via std::any, which keeps the bus generic without forcing a
//    central "god enum" of event types that every module must agree on.
//  - publish() copies the subscriber list under lock then invokes
//    callbacks outside the lock, so a handler may safely subscribe/
//    unsubscribe/publish without deadlocking.
//

#include <any>
#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace cmt::core {

class EventBus {
public:
    using SubscriptionId = std::uint64_t;
    using Handler = std::function<void(const std::any& payload)>;

    EventBus() = default;
    EventBus(const EventBus&) = delete;
    EventBus& operator=(const EventBus&) = delete;

    SubscriptionId subscribe(const std::string& event, Handler handler) {
        std::lock_guard lock(mutex_);
        const SubscriptionId id = next_id_++;
        subscribers_[event].push_back({id, std::move(handler)});
        return id;
    }

    void unsubscribe(const std::string& event, SubscriptionId id) {
        std::lock_guard lock(mutex_);
        auto it = subscribers_.find(event);
        if (it == subscribers_.end()) return;
        auto& vec = it->second;
        vec.erase(std::remove_if(vec.begin(), vec.end(),
                                  [&](const Entry& e) { return e.id == id; }),
                  vec.end());
    }

    template <typename T>
    void publish(const std::string& event, const T& payload) const {
        std::vector<Handler> handlers;
        {
            std::lock_guard lock(mutex_);
            auto it = subscribers_.find(event);
            if (it == subscribers_.end()) return;
            handlers.reserve(it->second.size());
            for (const auto& e : it->second) handlers.push_back(e.handler);
        }
        std::any boxed = payload;
        for (const auto& h : handlers) h(boxed);
    }

private:
    struct Entry {
        SubscriptionId id;
        Handler handler;
    };

    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::vector<Entry>> subscribers_;
    std::atomic<SubscriptionId> next_id_{1};
};

} // namespace cmt::core
