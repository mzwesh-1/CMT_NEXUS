#pragma once
//
// CMT_Nexus :: core/Module.hpp
//
// Every engine module (Speech, Language, NLP, Translation, Programming,
// Voice, Vision, AI, Networking, ...) implements IModule. This is the
// only thing the engine core knows about a module — nothing else.
// No module may depend on another module's concrete type; cross-module
// communication happens only through the EventBus (core/EventBus.hpp)
// or through small, explicit interfaces passed at construction time.
//

#include <string>
#include <string_view>

namespace cmt::core {

enum class ModuleState {
    Unloaded,
    Initialized,
    Running,
    Stopped,
    Failed
};

// Lightweight, allocation-free status type. Modules never throw across
// the public API boundary — they report failure through Status so the
// engine remains usable in embedded/automotive contexts where exceptions
// are frequently disabled (-fno-exceptions).
struct Status {
    bool ok{true};
    std::string message{};

    static Status success() { return Status{true, {}}; }
    static Status error(std::string msg) { return Status{false, std::move(msg)}; }

    explicit operator bool() const noexcept { return ok; }
};

// Base interface implemented by every module in the engine.
// Lifecycle: construct -> initialize() -> start() -> ... -> stop() -> destroy
class IModule {
public:
    virtual ~IModule() = default;

    // Human-readable, stable identifier, e.g. "language_engine".
    virtual std::string_view name() const noexcept = 0;

    // Semantic version of this module, independent of engine version.
    virtual std::string_view version() const noexcept = 0;

    // Allocate resources, load config/data. Must be idempotent-safe to
    // call once. Heavy I/O (model loading, lexicon loading) happens here,
    // never in the constructor, so construction stays cheap and
    // exception/error-free.
    virtual Status initialize() = 0;

    // Begin active operation (e.g. open audio device, start worker
    // threads). Optional for stateless modules — default is a no-op.
    virtual Status start() { return Status::success(); }

    // Stop active operation but keep loaded resources (can start() again).
    virtual Status stop() { return Status::success(); }

    // Current lifecycle state, useful for health checks / diagnostics.
    virtual ModuleState state() const noexcept = 0;
};

} // namespace cmt::core
