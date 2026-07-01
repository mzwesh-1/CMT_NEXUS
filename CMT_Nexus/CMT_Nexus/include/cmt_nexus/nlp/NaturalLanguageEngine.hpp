#pragma once
//
// CMT_Nexus :: nlp/NaturalLanguageEngine.hpp
//
// Tokenization, lightweight sentence structure, intent recognition and
// entity extraction. This module is intentionally rule/pattern based by
// default (fast, deterministic, embeddable) and exposes an IIntentModel
// hook so the AI Engine can swap in a learned classifier later without
// changing any caller code.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/Types.hpp"

#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cmt::nlp {

struct Token {
    std::string text;
    cmt::core::TextSpan span{};
    bool isWhitespace{false};
    bool isPunctuation{false};
};

struct Entity {
    std::string type;   // e.g. "NUMBER", "IDENTIFIER", "LANGUAGE_NAME", "FILENAME"
    std::string text;
    cmt::core::TextSpan span{};
    float confidence{1.0f};
};

struct Intent {
    std::string name;   // e.g. "create_function", "translate_text", "greet"
    float confidence{0.0f};
    std::unordered_map<std::string, std::string> slots;
};

struct NLUResult {
    std::vector<Token> tokens;
    Intent intent;
    std::vector<Entity> entities;
};

// Pluggable intent classifier — register custom rules/models per
// application domain (e.g. "robotics commands" vs "programming commands")
// without forking the engine.
using IntentRule = std::function<bool(const std::vector<Token>&, Intent& out)>;

class NaturalLanguageEngine final : public cmt::core::IModule {
public:
    NaturalLanguageEngine();
    ~NaturalLanguageEngine() override;

    std::string_view name() const noexcept override { return "nlp_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    std::vector<Token> tokenize(std::string_view text) const;
    std::vector<Entity> extractEntities(const std::vector<Token>& tokens) const;
    Intent recognizeIntent(const std::vector<Token>& tokens) const;

    // Full pipeline convenience call.
    NLUResult analyze(std::string_view text) const;

    // Register a domain-specific intent rule. Rules are tried in
    // registration order; first match wins.
    void registerIntentRule(std::string ruleName, IntentRule rule);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::nlp
