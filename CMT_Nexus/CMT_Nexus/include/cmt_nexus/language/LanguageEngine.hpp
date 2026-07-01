#pragma once
//
// CMT_Nexus :: language/LanguageEngine.hpp
//
// Detects which language a piece of text (or transcribed speech) is in,
// scores confidence, supports mixed-language ("code-switched") text which
// is extremely common in South African multilingual conversation, and
// offers a pluggable dialect hint hook.
//
// Implementation strategy: character-trigram frequency model per language,
// trained from small reference corpora in data/lexicons/. This is a
// classic, fast (O(text length)), dependency-free technique that works
// reasonably even with small training sets and needs no GPU/ML runtime —
// appropriate for embedded/automotive targets. The AI Engine module can
// later supply a neural LID model behind the *same* ILanguageEngine
// interface without any caller code changing.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/Types.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace cmt::language {

struct LanguageDetectionResult {
    cmt::core::Language primary{cmt::core::Language::Unknown};
    float confidence{0.0f};
    // Sorted, highest confidence first. Always includes `primary` at [0]
    // when non-empty.
    std::vector<cmt::core::LanguageScore> ranked;
};

// A single segment of text attributed to one detected language —
// the building block for code-switched / multilingual sentence analysis.
struct LanguageSegment {
    cmt::core::TextSpan span{};
    cmt::core::Language language{cmt::core::Language::Unknown};
    float confidence{0.0f};
};

// Abstract interface — lets the AI Engine or a third party plug in a
// stronger model later (e.g. a transformer-based LID) without touching
// any code that depends on ILanguageEngine.
class ILanguageEngine {
public:
    virtual ~ILanguageEngine() = default;
    virtual LanguageDetectionResult detect(std::string_view text) const = 0;
    virtual std::vector<LanguageSegment> detectSegments(std::string_view text) const = 0;
    virtual void setSupportedLanguages(std::vector<cmt::core::Language> langs) = 0;
};

// Default, dependency-free implementation: character n-gram model.
class LanguageEngine final : public cmt::core::IModule, public ILanguageEngine {
public:
    LanguageEngine();
    ~LanguageEngine() override;

    // --- IModule ---
    std::string_view name() const noexcept override { return "language_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    // --- ILanguageEngine ---
    LanguageDetectionResult detect(std::string_view text) const override;
    std::vector<LanguageSegment> detectSegments(std::string_view text) const override;
    void setSupportedLanguages(std::vector<cmt::core::Language> langs) override;

    // Optionally load/extend the n-gram model from a lexicon directory
    // at runtime (e.g. to add a new dialect's reference corpus).
    cmt::core::Status loadLexicons(const std::string& directoryPath);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::language
