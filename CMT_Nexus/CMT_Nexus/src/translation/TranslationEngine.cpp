#include "cmt_nexus/translation/TranslationEngine.hpp"

#include <algorithm>
#include <cctype>
#include <tuple>
#include <unordered_map>

namespace cmt::translation {

using cmt::core::Language;
using cmt::core::Status;
using cmt::core::ModuleState;

namespace {

std::string lower(std::string_view s) {
    std::string out(s);
    std::transform(out.begin(), out.end(), out.begin(),
                    [](unsigned char c) { return std::tolower(c); });
    return out;
}

struct PhraseKey {
    Language from, to;
    Domain domain;
    std::string source;
    bool operator==(const PhraseKey& o) const {
        return from == o.from && to == o.to && domain == o.domain && source == o.source;
    }
};

struct PhraseKeyHash {
    std::size_t operator()(const PhraseKey& k) const {
        std::size_t h = std::hash<int>{}(static_cast<int>(k.from));
        h ^= std::hash<int>{}(static_cast<int>(k.to)) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<int>{}(static_cast<int>(k.domain)) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<std::string>{}(k.source) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};

} // namespace

struct TranslationEngine::Impl {
    std::unordered_map<PhraseKey, std::string, PhraseKeyHash> phraseTable;
    std::shared_ptr<ITranslationProvider> provider; // optional override

    void seed() {
        using D = Domain;
        auto add = [&](Language f, Language t, D d, std::string s, std::string tgt) {
            phraseTable[{f, t, d, lower(s)}] = std::move(tgt);
        };

        // General greetings/utility phrases (seed set; extend via addPhrase
        // or by loading data/lexicons/*.tsv at startup).
        add(Language::English, Language::Zulu, D::General, "hello", "sawubona");
        add(Language::English, Language::Zulu, D::General, "thank you", "ngiyabonga");
        add(Language::Zulu, Language::English, D::General, "sawubona", "hello");
        add(Language::Zulu, Language::English, D::General, "ngiyabonga", "thank you");

        add(Language::English, Language::Xhosa, D::General, "hello", "molo");
        add(Language::Xhosa, Language::English, D::General, "molo", "hello");

        add(Language::English, Language::Afrikaans, D::General, "hello", "hallo");
        add(Language::Afrikaans, Language::English, D::General, "hallo", "hello");

        add(Language::English, Language::Sesotho, D::General, "hello", "dumela");
        add(Language::Sesotho, Language::English, D::General, "dumela", "hello");

        // Programming-domain phrases: spoken instruction -> canonical
        // English programming intent phrase consumed by ProgrammingEngine.
        add(Language::Zulu, Language::English, D::Programming,
            "yakha umsebenzi", "create a function");
        add(Language::Zulu, Language::English, D::Programming,
            "bonisa", "print");
        add(Language::Xhosa, Language::English, D::Programming,
            "yenza umsebenzi", "create a function");
        add(Language::Afrikaans, Language::English, D::Programming,
            "skep funksie", "create a function");
        add(Language::Afrikaans, Language::English, D::Programming,
            "druk", "print");
        add(Language::Sesotho, Language::English, D::Programming,
            "etsa mosebetsi", "create a function");
    }
};

TranslationEngine::TranslationEngine() : impl_(std::make_unique<Impl>()) {
    impl_->seed();
}
TranslationEngine::~TranslationEngine() = default;

Status TranslationEngine::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}

void TranslationEngine::setProvider(std::shared_ptr<ITranslationProvider> provider) {
    impl_->provider = std::move(provider);
}

void TranslationEngine::addPhrase(Language from, Language to, Domain domain,
                                   std::string sourcePhrase, std::string targetPhrase) {
    impl_->phraseTable[{from, to, domain, lower(sourcePhrase)}] = std::move(targetPhrase);
}

TranslationResult TranslationEngine::translate(const TranslationRequest& request) const {
    // 1. If a custom provider (e.g. AI-backed) is installed, prefer it.
    if (impl_->provider) {
        if (auto r = impl_->provider->translate(request)) return *r;
    }

    // 2. Exact / substring phrase-table lookup (deterministic, fast,
    //    appropriate for embedded/offline use).
    std::string needle = lower(request.text);
    PhraseKey key{request.from, request.to, request.domain, needle};
    auto it = impl_->phraseTable.find(key);
    if (it != impl_->phraseTable.end()) {
        return TranslationResult{it->second, 0.95f, false};
    }

    // Try substring match within longer utterances, e.g. "please bonisa x".
    for (auto& [k, target] : impl_->phraseTable) {
        if (k.from == request.from && k.to == request.to && k.domain == request.domain) {
            if (needle.find(k.source) != std::string::npos) {
                return TranslationResult{target, 0.6f, false};
            }
        }
    }

    // 3. No match: pass through untranslated with low confidence rather
    //    than fabricating output — callers can route this to an AI
    //    Engine-backed provider or surface "translation unavailable".
    return TranslationResult{request.text, 0.0f, true};
}

} // namespace cmt::translation
