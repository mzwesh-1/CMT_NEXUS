#include "doctest.h"
#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"

using namespace cmt::nlp;

TEST_CASE("NLP tokenizes basic sentence") {
    NaturalLanguageEngine nlp; nlp.initialize();
    auto tokens = nlp.tokenize("create a function called greet");
    CHECK(!tokens.empty());
    // Non-whitespace tokens should include the words
    int words = 0;
    for (auto& t : tokens) if (!t.isWhitespace && !t.isPunctuation) ++words;
    CHECK(words == 5);
}

TEST_CASE("NLP recognizes create_function intent") {
    NaturalLanguageEngine nlp; nlp.initialize();
    auto r = nlp.analyze("create a function called calculate");
    CHECK(r.intent.name == "create_function");
    CHECK(r.intent.confidence > 0.0f);
}

TEST_CASE("NLP recognizes print intent") {
    NaturalLanguageEngine nlp; nlp.initialize();
    auto r = nlp.analyze("print Hello World");
    CHECK(r.intent.name == "print_statement");
}

TEST_CASE("NLP extracts NUMBER entity") {
    NaturalLanguageEngine nlp; nlp.initialize();
    auto r = nlp.analyze("create variable x equals 42");
    bool found = false;
    for (auto& e : r.entities) if (e.type == "NUMBER" && e.text == "42") found = true;
    CHECK(found);
}

TEST_CASE("NLP custom intent rule overrides builtins") {
    NaturalLanguageEngine nlp; nlp.initialize();
    nlp.registerIntentRule("test_rule", [](const std::vector<Token>& toks, Intent& out) {
        for (auto& t : toks) if (t.text == "CUSTOM") { out.name = "custom_intent"; out.confidence = 1.0f; return true; }
        return false;
    });
    auto r = nlp.analyze("do CUSTOM now");
    CHECK(r.intent.name == "custom_intent");
}
