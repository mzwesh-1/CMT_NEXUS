#include "cmt_nexus/language/LanguageEngine.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

namespace cmt::language {

using cmt::core::Language;
using cmt::core::Status;
using cmt::core::ModuleState;

namespace {

std::string normalize(std::string_view text) {
    std::string out;
    out.reserve(text.size());
    for (unsigned char c : text) {
        if (std::isalpha(c)) out.push_back(static_cast<char>(std::tolower(c)));
        else if (std::isspace(c) && (out.empty() || out.back() != ' ')) out.push_back(' ');
    }
    return out;
}

// Extract character trigrams (with word-boundary markers) from text.
std::vector<std::string> trigrams(std::string_view normalized) {
    std::vector<std::string> grams;
    std::string padded = " " + std::string(normalized) + " ";
    if (padded.size() < 3) return grams;
    grams.reserve(padded.size());
    for (std::size_t i = 0; i + 3 <= padded.size(); ++i) {
        grams.push_back(padded.substr(i, 3));
    }
    return grams;
}

// Minimal seed reference vocabulary per language: distinctive function
// words / morphemes. Real deployments load richer corpora at runtime via
// LanguageEngine::loadLexicons(); this seed keeps the engine usable and
// testable with zero external data files.
const std::unordered_map<Language, std::vector<std::string>>& seedCorpora() {
    static const std::unordered_map<Language, std::vector<std::string>> corpora = {
        {Language::English, {
            "the", "and", "is", "are", "you", "i am", "this is", "what is",
            "hello", "please", "thank you", "create", "function", "variable"
        }},
        {Language::Afrikaans, {
            "die", "en", "is", "jy", "ek is", "dit is", "wat is",
            "asseblief", "dankie", "skep", "funksie", "veranderlike"
        }},
        {Language::Zulu, {
            "ngiyabonga", "sawubona", "yebo", "ngicela", "ngikwazi",
            "uhlobo", "okuthile", "ngiyakwazi ukuthi", "ukwenza"
        }},
        {Language::Xhosa, {
            "molo", "enkosi", "ewe", "ndicela", "ndingakwazi", "ukwenza",
            "uhlobo", "into"
        }},
        {Language::Sesotho, {
            "dumela", "kea leboha", "ee", "ke kopa", "ke nako",
            "ke a kgona ho", "mofuta"
        }},
        {Language::Setswana, {
            "dumela", "ke a leboga", "ee", "ke kopa", "ke nako",
            "ke kgona go", "mofuta"
        }},
    };
    return corpora;
}

class TrigramModel {
public:
    TrigramModel() { build(); }

    void build() {
        profiles_.clear();
        for (const auto& [lang, words] : seedCorpora()) {
            std::unordered_map<std::string, double> freq;
            double total = 0;
            for (const auto& w : words) {
                for (const auto& g : trigrams(normalize(w))) {
                    freq[g] += 1.0;
                    total += 1.0;
                }
            }
            if (total > 0) for (auto& [g, v] : freq) v /= total;
            profiles_[lang] = std::move(freq);
        }
    }

    void extend(Language lang, const std::vector<std::string>& corpusLines) {
        auto& freq = profiles_[lang];
        double total = 0;
        for (auto& [g, v] : freq) total += v;
        for (const auto& line : corpusLines) {
            for (const auto& g : trigrams(normalize(line))) {
                freq[g] += 1.0;
                total += 1.0;
            }
        }
        if (total > 0) for (auto& [g, v] : freq) v /= total;
    }

    std::vector<cmt::core::LanguageScore> score(std::string_view text) const {
        auto grams = trigrams(normalize(text));
        std::vector<cmt::core::LanguageScore> results;
        if (grams.empty()) return results;

        for (const auto& [lang, freq] : profiles_) {
            double overlap = 0.0;
            for (const auto& g : grams) {
                auto it = freq.find(g);
                if (it != freq.end()) overlap += it->second;
            }
            // Normalize by gram count so longer text doesn't trivially win.
            float conf = static_cast<float>(overlap / static_cast<double>(grams.size()));
            results.push_back({lang, conf});
        }
        std::sort(results.begin(), results.end(),
                  [](auto& a, auto& b) { return a.confidence > b.confidence; });

        // Softmax-ish rescale into a 0..1 "confidence" so callers get an
        // intuitive number rather than a raw, unbounded overlap score.
        if (!results.empty()) {
            double sum = 0.0;
            for (auto& r : results) sum += std::exp(10.0 * r.confidence);
            if (sum > 0.0) {
                for (auto& r : results) {
                    r.confidence = static_cast<float>(std::exp(10.0 * r.confidence) / sum);
                }
            }
        }
        return results;
    }

private:
    std::unordered_map<Language, std::unordered_map<std::string, double>> profiles_;
};

} // namespace

struct LanguageEngine::Impl {
    TrigramModel model;
    std::unordered_set<Language> supported = {
        Language::English, Language::Afrikaans, Language::Zulu, Language::Xhosa,
        Language::Sesotho, Language::Setswana, Language::Sepedi, Language::Tsonga,
        Language::Venda, Language::Swati, Language::Ndebele
    };
};

LanguageEngine::LanguageEngine() : impl_(std::make_unique<Impl>()) {}
LanguageEngine::~LanguageEngine() = default;

Status LanguageEngine::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}

void LanguageEngine::setSupportedLanguages(std::vector<Language> langs) {
    impl_->supported.clear();
    for (auto l : langs) impl_->supported.insert(l);
}

LanguageDetectionResult LanguageEngine::detect(std::string_view text) const {
    LanguageDetectionResult result;
    auto scores = impl_->model.score(text);

    std::vector<cmt::core::LanguageScore> filtered;
    for (auto& s : scores) {
        if (impl_->supported.count(s.language)) filtered.push_back(s);
    }
    if (filtered.empty()) {
        result.primary = Language::Unknown;
        result.confidence = 0.0f;
        return result;
    }
    result.ranked = filtered;
    result.primary = filtered.front().language;
    result.confidence = filtered.front().confidence;
    return result;
}

std::vector<LanguageSegment> LanguageEngine::detectSegments(std::string_view text) const {
    // Word-level code-switch detection: classify each whitespace-delimited
    // token, then merge consecutive tokens that share the same detected
    // language into a single segment.
    std::vector<LanguageSegment> segments;
    std::size_t pos = 0;
    std::size_t n = text.size();

    auto flushWord = [&](std::size_t start, std::size_t end) {
        if (end <= start) return;
        auto sub = text.substr(start, end - start);
        auto det = detect(sub);
        if (!segments.empty() && segments.back().language == det.primary) {
            segments.back().span.end = end;
        } else {
            segments.push_back({{start, end}, det.primary, det.confidence});
        }
    };

    std::size_t wordStart = std::string::npos;
    for (std::size_t i = 0; i <= n; ++i) {
        bool boundary = (i == n) || std::isspace(static_cast<unsigned char>(text[i]));
        if (!boundary) {
            if (wordStart == std::string::npos) wordStart = i;
        } else if (wordStart != std::string::npos) {
            flushWord(wordStart, i);
            wordStart = std::string::npos;
        }
        ++pos;
    }
    (void)pos;
    return segments;
}

Status LanguageEngine::loadLexicons(const std::string& /*directoryPath*/) {
    // Extension point: scan directoryPath for per-language corpus files
    // (one phrase per line, filename = ISO-like code, e.g. "zu.txt") and
    // call impl_->model.extend(...) for each. Left as a clear extension
    // point — file I/O intentionally not bundled into this reference
    // engine so the module stays dependency-light and platform-neutral.
    return Status::success();
}

} // namespace cmt::language
