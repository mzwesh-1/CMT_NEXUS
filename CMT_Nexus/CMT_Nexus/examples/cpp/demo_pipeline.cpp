//
#include <sstream>
// CMT_Nexus — Full spoken-instruction pipeline demo
// Simulates processing text in multiple African languages and generating
// code from each. Mimics the kind of workload a voice-coding assistant
// like CMT_Voice would run.
//
#include "cmt_nexus/cmt_nexus.hpp"
#include <iostream>
#include <vector>

struct Utterance { std::string text; cmt::core::Language lang; };

int main() {
    std::cout << "=== CMT_Nexus Pipeline Demo ===\n\n";

    cmt::language::LanguageEngine       langEng;
    cmt::translation::TranslationEngine translator;
    cmt::nlp::NaturalLanguageEngine     nlp;
    cmt::programming::ProgrammingEngine programmer;
    cmt::code_intelligence::CodeIntelligence ci;

    langEng.initialize();
    translator.initialize();
    nlp.initialize();
    programmer.initialize();
    ci.initialize();

    std::vector<Utterance> utterances = {
        {"yakha umsebenzi",  cmt::core::Language::Zulu},
        {"skep funksie",     cmt::core::Language::Afrikaans},
        {"yenza umsebenzi",  cmt::core::Language::Xhosa},
        {"etsa mosebetsi",   cmt::core::Language::Sesotho},
        {"create a class",   cmt::core::Language::English},
        {"print ngiyabonga", cmt::core::Language::Zulu},
    };

    for (auto& u : utterances) {
        std::cout << "─────────────────────────────────────\n";
        std::cout << "Speaker (" << cmt::core::toString(u.lang) << "): \"" << u.text << "\"\n";

        cmt::translation::TranslationRequest req;
        req.text   = u.text;
        req.from   = u.lang;
        req.to     = cmt::core::Language::English;
        req.domain = cmt::translation::Domain::Programming;
        auto tr    = translator.translate(req);

        std::cout << "  Translated: \"" << tr.text << "\""
                  << (tr.usedFallback ? " [passthrough]" : "") << "\n";

        auto nlu = nlp.analyze(tr.text);
        std::cout << "  Intent    : " << nlu.intent.name << "\n";

        auto maybe = programmer.fromSpokenInstruction(nlp, tr.text, cmt::programming::TargetLanguage::Python);
        if (maybe) {
            std::cout << "  Python    :\n";
            std::istringstream ss(maybe->source);
            std::string line;
            while (std::getline(ss, line)) std::cout << "    " << line << "\n";
        }
    }
    std::cout << "─────────────────────────────────────\n";
    return 0;
}
