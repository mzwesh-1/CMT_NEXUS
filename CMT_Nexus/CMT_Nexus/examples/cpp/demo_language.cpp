//
// CMT_Nexus — Language Engine deep-dive demo
//
#include "cmt_nexus/language/LanguageEngine.hpp"
#include <iostream>

int main() {
    std::cout << "=== Language Detection Demo ===\n\n";

    cmt::language::LanguageEngine eng;
    eng.initialize();

    std::vector<std::pair<std::string, std::string>> samples = {
        {"English",   "hello thank you create function variable"},
        {"Zulu",      "sawubona ngiyabonga yebo"},
        {"Xhosa",     "molo enkosi ewe"},
        {"Afrikaans", "hallo dankie die funksie"},
        {"Sesotho",   "dumela kea leboha ee"},
    };

    for (auto& [label, text] : samples) {
        auto r = eng.detect(text);
        std::cout << label << " sample:\n";
        std::cout << "  text      = \"" << text << "\"\n";
        std::cout << "  detected  = " << cmt::core::toString(r.primary)
                  << "  (" << r.confidence * 100.0f << "%)\n";
        std::cout << "  top-3: ";
        int n = 0;
        for (auto& s : r.ranked) {
            if (n++ >= 3) break;
            std::cout << cmt::core::toString(s.language)
                      << "(" << int(s.confidence*100) << "%) ";
        }
        std::cout << "\n\n";
    }
    return 0;
}
