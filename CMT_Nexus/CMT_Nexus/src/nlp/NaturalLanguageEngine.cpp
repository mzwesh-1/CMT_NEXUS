#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"

#include <cctype>
#include <regex>
#include <vector>

namespace cmt::nlp {

using cmt::core::Status;
using cmt::core::ModuleState;

struct NaturalLanguageEngine::Impl {
    std::vector<std::pair<std::string, IntentRule>> rules;
};

NaturalLanguageEngine::NaturalLanguageEngine() : impl_(std::make_unique<Impl>()) {}
NaturalLanguageEngine::~NaturalLanguageEngine() = default;

Status NaturalLanguageEngine::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}

void NaturalLanguageEngine::registerIntentRule(std::string ruleName, IntentRule rule) {
    impl_->rules.emplace_back(std::move(ruleName), std::move(rule));
}

std::vector<Token> NaturalLanguageEngine::tokenize(std::string_view text) const {
    std::vector<Token> tokens;
    std::size_t i = 0, n = text.size();
    while (i < n) {
        unsigned char c = text[i];
        if (std::isspace(c)) {
            std::size_t start = i;
            while (i < n && std::isspace(static_cast<unsigned char>(text[i]))) ++i;
            tokens.push_back({std::string(text.substr(start, i - start)), {start, i}, true, false});
        } else if (std::ispunct(c)) {
            tokens.push_back({std::string(1, static_cast<char>(c)), {i, i + 1}, false, true});
            ++i;
        } else {
            std::size_t start = i;
            while (i < n && !std::isspace(static_cast<unsigned char>(text[i]))
                          && !std::ispunct(static_cast<unsigned char>(text[i]))) ++i;
            tokens.push_back({std::string(text.substr(start, i - start)), {start, i}, false, false});
        }
    }
    return tokens;
}

std::vector<Entity> NaturalLanguageEngine::extractEntities(const std::vector<Token>& tokens) const {
    std::vector<Entity> entities;
    static const std::regex numberRe(R"(^-?\d+(\.\d+)?$)");
    static const std::regex identifierRe(R"(^[A-Za-z_][A-Za-z0-9_]*$)");
    static const std::regex filenameRe(R"(^[\w\-]+\.[A-Za-z0-9]+$)");

    for (const auto& tok : tokens) {
        if (tok.isWhitespace || tok.isPunctuation) continue;
        if (std::regex_match(tok.text, numberRe)) {
            entities.push_back({"NUMBER", tok.text, tok.span, 1.0f});
        } else if (std::regex_match(tok.text, filenameRe)) {
            entities.push_back({"FILENAME", tok.text, tok.span, 0.9f});
        } else if (std::regex_match(tok.text, identifierRe) &&
                   tok.text.size() > 1 &&
                   std::any_of(tok.text.begin(), tok.text.end(), [](char c){ return std::isupper((unsigned char)c); })) {
            entities.push_back({"IDENTIFIER", tok.text, tok.span, 0.6f});
        }
    }
    return entities;
}

Intent NaturalLanguageEngine::recognizeIntent(const std::vector<Token>& tokens) const {
    for (auto& [ruleName, rule] : impl_->rules) {
        Intent intent;
        if (rule(tokens, intent)) {
            if (intent.name.empty()) intent.name = ruleName;
            return intent;
        }
    }

    // Built-in fallback heuristics covering common command verbs spoken
    // across programming + general assistant use cases. Real deployments
    // register richer domain rules via registerIntentRule(), or swap in
    // an AI Engine-backed classifier.
    std::string lowered;
    for (auto& t : tokens) if (!t.isWhitespace) {
        for (char c : t.text) lowered.push_back(static_cast<char>(std::tolower((unsigned char)c)));
        lowered.push_back(' ');
    }

    struct Pattern { const char* needle; const char* intent; };
    static const std::vector<Pattern> patterns = {
        {"create function", "create_function"},
        {"create a function", "create_function"},
        {"create class", "create_class"},
        {"create variable", "create_variable"},
        {"translate", "translate_text"},
        {"print", "print_statement"},
        {"loop", "create_loop"},
        {"for each", "create_loop"},
        {"if", "create_conditional"},
        {"hello", "greet"},
        {"sawubona", "greet"},
        {"molo", "greet"},
        {"dumela", "greet"},
        {"stop", "stop_command"},
        {"run", "execute_command"},
    };

    for (auto& p : patterns) {
        if (lowered.find(p.needle) != std::string::npos) {
            Intent intent;
            intent.name = p.intent;
            intent.confidence = 0.75f;
            return intent;
        }
    }

    Intent unknown;
    unknown.name = "unknown";
    unknown.confidence = 0.0f;
    return unknown;
}

NLUResult NaturalLanguageEngine::analyze(std::string_view text) const {
    NLUResult result;
    result.tokens = tokenize(text);
    result.intent = recognizeIntent(result.tokens);
    result.entities = extractEntities(result.tokens);
    return result;
}

} // namespace cmt::nlp
