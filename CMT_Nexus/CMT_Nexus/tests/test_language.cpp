#include "doctest.h"
#include "cmt_nexus/language/LanguageEngine.hpp"
#include <string>

using namespace cmt::language;
using cmt::core::Language;
#define LANG_EQ(a,b) CHECK(static_cast<int>(a) == static_cast<int>(b))

TEST_CASE("LanguageEngine initializes cleanly") {
    LanguageEngine eng;
    auto s = eng.initialize();
    CHECK(s.ok);
    CHECK(eng.state() == cmt::core::ModuleState::Initialized);
}
TEST_CASE("LanguageEngine detects English") {
    LanguageEngine eng; eng.initialize();
    auto r = eng.detect("create a function called calculate");
    LANG_EQ(r.primary, Language::English);
    CHECK(r.confidence > 0.0f);
}
TEST_CASE("LanguageEngine detects Zulu greeting") {
    LanguageEngine eng; eng.initialize();
    auto r = eng.detect("sawubona ngiyabonga");
    LANG_EQ(r.primary, Language::Zulu);
}
TEST_CASE("LanguageEngine detects Afrikaans") {
    LanguageEngine eng; eng.initialize();
    auto r = eng.detect("die funksie skep veranderlike");
    LANG_EQ(r.primary, Language::Afrikaans);
}
TEST_CASE("LanguageEngine ranked results sorted descending") {
    LanguageEngine eng; eng.initialize();
    auto r = eng.detect("hello please create function");
    REQUIRE(!r.ranked.empty());
    for (std::size_t i = 1; i < r.ranked.size(); ++i)
        CHECK(r.ranked[i-1].confidence >= r.ranked[i].confidence);
}
TEST_CASE("LanguageEngine segment detection on mixed text") {
    LanguageEngine eng; eng.initialize();
    auto segs = eng.detectSegments("hello sawubona");
    CHECK(!segs.empty());
}
