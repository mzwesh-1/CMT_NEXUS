#include "doctest.h"
//
// End-to-end pipeline test:
// African-language spoken instruction → Translation → NLU → Code generation
//
#include "cmt_nexus/language/LanguageEngine.hpp"
#include "cmt_nexus/translation/TranslationEngine.hpp"
#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"
#include "cmt_nexus/programming/ProgrammingEngine.hpp"
#include "cmt_nexus/code_intelligence/CodeIntelligence.hpp"

TEST_CASE("Full pipeline: Zulu -> English -> Python function") {
    cmt::language::LanguageEngine     langEng;
    cmt::translation::TranslationEngine  translator;
    cmt::nlp::NaturalLanguageEngine    nlp;
    cmt::programming::ProgrammingEngine  programmer;
    cmt::code_intelligence::CodeIntelligence ci;

    langEng.initialize();
    translator.initialize();
    nlp.initialize();
    programmer.initialize();
    ci.initialize();

    // Step 1: speaker says something in Zulu
    std::string utterance = "yakha umsebenzi";

    // Step 2: detect language
    auto detected = langEng.detect(utterance);
    CHECK(static_cast<int>(detected.primary) == static_cast<int>(cmt::core::Language::Zulu));

    // Step 3: translate to English (programming domain)
    cmt::translation::TranslationRequest req;
    req.text   = utterance;
    req.from   = detected.primary;
    req.to     = cmt::core::Language::English;
    req.domain = cmt::translation::Domain::Programming;
    auto translated = translator.translate(req);
    CHECK(!translated.usedFallback);
    CHECK(translated.text == "create a function");

    // Step 4: NLU on the English phrasing
    auto nlu = nlp.analyze(translated.text);
    CHECK(nlu.intent.name == "create_function");

    // Step 5: generate Python code
    auto maybe = programmer.interpret(nlu);
    REQUIRE(maybe.has_value());
    auto code = programmer.generate(*maybe, cmt::programming::TargetLanguage::Python);
    CHECK(code.source.find("def ") != std::string::npos);

    // Step 6: validate structure
    auto validation = ci.validate(code.source);
    CHECK(validation.valid);
}

TEST_CASE("Full pipeline: Afrikaans -> English -> C++ class") {
    cmt::translation::TranslationEngine  translator;
    cmt::nlp::NaturalLanguageEngine    nlp;
    cmt::programming::ProgrammingEngine  programmer;

    translator.initialize();
    nlp.initialize();
    programmer.initialize();

    cmt::translation::TranslationRequest req;
    req.text   = "skep funksie";
    req.from   = cmt::core::Language::Afrikaans;
    req.to     = cmt::core::Language::English;
    req.domain = cmt::translation::Domain::Programming;

    auto translated = translator.translate(req);
    auto nlu = nlp.analyze(translated.text);
    auto maybe = programmer.interpret(nlu);
    REQUIRE(maybe.has_value());
    auto code = programmer.generate(*maybe, cmt::programming::TargetLanguage::Cpp);
    CHECK(code.source.find("void") != std::string::npos);
}
