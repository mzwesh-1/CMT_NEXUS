#pragma once
//
// CMT_Nexus :: translation/TranslationEngine.hpp
//
// Bidirectional, context-aware translation between supported languages,
// plus a specialized mode for translating *programming concepts* (e.g.
// "create a function called X" <-> "yakha umsebenzi obizwa X") so spoken
// African-language instructions can flow straight into the Programming
// Engine. Backed by a pluggable dictionary/phrase-table by default;
// the AI Engine can register a neural translator behind the same
// ITranslationProvider interface.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/Types.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

namespace cmt::translation {

enum class Domain { General, Programming };

struct TranslationRequest {
    std::string text;
    cmt::core::Language from{cmt::core::Language::Unknown}; // Unknown => auto-detect by caller
    cmt::core::Language to{cmt::core::Language::English};
    Domain domain{Domain::General};
    // Optional surrounding context (previous turn) to help disambiguate.
    std::string context;
};

struct TranslationResult {
    std::string text;
    float confidence{0.0f};
    bool usedFallback{false}; // true if translation fell back to closest-match/passthrough
};

// Pluggable provider — phrase-table based by default, swappable with an
// AI Engine-backed neural translator implementing the same interface.
class ITranslationProvider {
public:
    virtual ~ITranslationProvider() = default;
    virtual std::optional<TranslationResult> translate(const TranslationRequest& req) const = 0;
};

class TranslationEngine final : public cmt::core::IModule {
public:
    TranslationEngine();
    ~TranslationEngine() override;

    std::string_view name() const noexcept override { return "translation_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    TranslationResult translate(const TranslationRequest& request) const;

    // Register/extend phrase pairs at runtime, e.g. loaded from
    // data/lexicons/<lang>_phrases.tsv.
    void addPhrase(cmt::core::Language from, cmt::core::Language to,
                    Domain domain, std::string sourcePhrase, std::string targetPhrase);

    // Swap the underlying provider (e.g. for an AI-backed translator).
    void setProvider(std::shared_ptr<ITranslationProvider> provider);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::translation
