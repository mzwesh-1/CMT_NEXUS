//
// CMT_Nexus — Basic API demo
// Shows all engines constructing and initializing, then running a
// single detect + translate + code-generate round-trip.
//
#include "cmt_nexus/cmt_nexus.hpp"
#include <iostream>

int main() {
    std::cout << "=== CMT_Nexus Basic Demo ===\n\n";

    // Construct all engines — each is independent, no cross-dependency.
    cmt::language::LanguageEngine      language;
    cmt::translation::TranslationEngine translator;
    cmt::nlp::NaturalLanguageEngine    nlp;
    cmt::programming::ProgrammingEngine programmer;
    cmt::code_intelligence::CodeIntelligence ci;
    cmt::voice::VoiceEngine            voice;
    cmt::ai::AIEngine                  ai;

    language.initialize();
    translator.initialize();
    nlp.initialize();
    programmer.initialize();
    ci.initialize();
    voice.initialize();
    ai.initialize();

    std::cout << "[OK] All modules initialized.\n\n";

    // ── 1. Language Detection ─────────────────────────────────────────
    std::string text = "sawubona ngicela usizo";
    auto detection = language.detect(text);
    std::cout << "Input text   : \"" << text << "\"\n";
    std::cout << "Language     : " << cmt::core::toString(detection.primary)
              << "  (confidence " << detection.confidence << ")\n\n";

    // ── 2. Translation ────────────────────────────────────────────────
    cmt::translation::TranslationRequest req;
    req.text   = "yakha umsebenzi";
    req.from   = cmt::core::Language::Zulu;
    req.to     = cmt::core::Language::English;
    req.domain = cmt::translation::Domain::Programming;

    auto translated = translator.translate(req);
    std::cout << "Zulu phrase  : \"" << req.text << "\"\n";
    std::cout << "English      : \"" << translated.text
              << "\"  (confidence " << translated.confidence << ")\n\n";

    // ── 3. NLU ───────────────────────────────────────────────────────
    auto nlu = nlp.analyze(translated.text);
    std::cout << "Intent       : " << nlu.intent.name
              << "  (confidence " << nlu.intent.confidence << ")\n";
    std::cout << "Entities     : " << nlu.entities.size() << " found\n\n";

    // ── 4. Code Generation ────────────────────────────────────────────
    using TL = cmt::programming::TargetLanguage;
    for (auto tl : {TL::Python, TL::Cpp, TL::Java, TL::JavaScript}) {
        auto maybe = programmer.fromSpokenInstruction(nlp, translated.text, tl);
        if (!maybe) { std::cout << "  No code generated for " << cmt::programming::toString(tl) << "\n"; continue; }
        auto validation = ci.validate(maybe->source);
        std::cout << "── " << cmt::programming::toString(tl) << " ──\n"
                  << maybe->source
                  << "   valid=" << (validation.valid ? "yes" : "NO") << "\n\n";
    }

    return 0;
}
