#include "doctest.h"
#include "cmt_nexus/translation/TranslationEngine.hpp"

using namespace cmt::translation;
using cmt::core::Language;

TEST_CASE("TranslationEngine: English->Zulu greeting") {
    TranslationEngine te; te.initialize();
    auto r = te.translate({"hello", Language::English, Language::Zulu});
    CHECK(r.text == "sawubona");
    CHECK(r.confidence > 0.5f);
    CHECK(!r.usedFallback);
}

TEST_CASE("TranslationEngine: Zulu->English programming phrase") {
    TranslationEngine te; te.initialize();
    auto r = te.translate({"yakha umsebenzi", Language::Zulu, Language::English, Domain::Programming});
    CHECK(r.text == "create a function");
    CHECK(!r.usedFallback);
}

TEST_CASE("TranslationEngine: unknown phrase uses passthrough fallback") {
    TranslationEngine te; te.initialize();
    auto r = te.translate({"xyzzy", Language::Zulu, Language::English});
    CHECK(r.usedFallback);
    CHECK(r.text == "xyzzy");
}

TEST_CASE("TranslationEngine: addPhrase extends at runtime") {
    TranslationEngine te; te.initialize();
    te.addPhrase(Language::Sesotho, Language::English, Domain::General, "re a bua", "we are talking");
    auto r = te.translate({"re a bua", Language::Sesotho, Language::English});
    CHECK(r.text == "we are talking");
}
