#include "cmt_nexus/core/Types.hpp"
#include <unordered_map>
#include <algorithm>
#include <cctype>

namespace cmt::core {

std::string_view toString(Language lang) noexcept {
    switch (lang) {
        case Language::English:   return "en";
        case Language::Afrikaans: return "af";
        case Language::Zulu:      return "zu";
        case Language::Xhosa:     return "xh";
        case Language::Sesotho:   return "st";
        case Language::Setswana:  return "tn";
        case Language::Sepedi:    return "nso";
        case Language::Tsonga:    return "ts";
        case Language::Venda:     return "ve";
        case Language::Swati:     return "ss";
        case Language::Ndebele:   return "nr";
        case Language::Other:     return "other";
        default:                  return "unknown";
    }
}

Language languageFromCode(std::string_view code) noexcept {
    std::string lower(code);
    std::transform(lower.begin(), lower.end(), lower.begin(),
                    [](unsigned char c) { return std::tolower(c); });

    static const std::unordered_map<std::string, Language> table = {
        {"en", Language::English}, {"eng", Language::English},
        {"af", Language::Afrikaans}, {"afr", Language::Afrikaans},
        {"zu", Language::Zulu}, {"zul", Language::Zulu},
        {"xh", Language::Xhosa}, {"xho", Language::Xhosa},
        {"st", Language::Sesotho}, {"sot", Language::Sesotho},
        {"tn", Language::Setswana}, {"tsn", Language::Setswana},
        {"nso", Language::Sepedi},
        {"ts", Language::Tsonga}, {"tso", Language::Tsonga},
        {"ve", Language::Venda}, {"ven", Language::Venda},
        {"ss", Language::Swati}, {"ssw", Language::Swati},
        {"nr", Language::Ndebele}, {"nbl", Language::Ndebele},
    };
    auto it = table.find(lower);
    return it != table.end() ? it->second : Language::Unknown;
}

} // namespace cmt::core
