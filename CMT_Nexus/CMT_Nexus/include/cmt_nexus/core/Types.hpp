#pragma once
//
// CMT_Nexus :: core/Types.hpp
//
// Shared value types used across module boundaries. Kept dependency-free
// (no module-specific headers) so any module can include this without
// pulling in unrelated subsystems.
//

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace cmt::core {

// South African / regional African languages targeted at launch.
// Unknown/Other lets the engine degrade gracefully instead of crashing
// when a new language is added to data/lexicons before code catches up.
enum class Language : std::uint16_t {
    Unknown = 0,
    English,
    Afrikaans,
    Zulu,        // isiZulu
    Xhosa,       // isiXhosa
    Sesotho,     // Sesotho
    Setswana,
    Sepedi,      // Sesotho sa Leboa / Northern Sotho
    Tsonga,      // Xitsonga
    Venda,       // Tshivenda
    Swati,       // siSwati
    Ndebele,     // isiNdebele
    Other
};

std::string_view toString(Language lang) noexcept;
Language languageFromCode(std::string_view isoLikeCode) noexcept;

struct LanguageScore {
    Language language{Language::Unknown};
    float confidence{0.0f}; // 0.0 - 1.0
};

// A generic confidence-scored result wrapper used by Language ID,
// Intent Recognition, OCR, etc. so downstream consumers have one
// consistent shape to reason about regardless of which module produced it.
template <typename T>
struct Scored {
    T value{};
    float confidence{0.0f};
};

struct TextSpan {
    std::size_t begin{0};
    std::size_t end{0};
};

} // namespace cmt::core
