#include "doctest.h"
#include "cmt_nexus/programming/ProgrammingEngine.hpp"
#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"

using namespace cmt::programming;
using namespace cmt::nlp;

TEST_CASE("ProgrammingEngine: Python function generation") {
    NaturalLanguageEngine nlp; nlp.initialize();
    ProgrammingEngine pe; pe.initialize();
    auto result = pe.fromSpokenInstruction(nlp, "create a function", TargetLanguage::Python);
    REQUIRE(result.has_value());
    CHECK(result->source.find("def ") != std::string::npos);
    CHECK(result->syntaxValid);
}

TEST_CASE("ProgrammingEngine: C++ function generation") {
    NaturalLanguageEngine nlp; nlp.initialize();
    ProgrammingEngine pe; pe.initialize();
    auto result = pe.fromSpokenInstruction(nlp, "create a function", TargetLanguage::Cpp);
    REQUIRE(result.has_value());
    CHECK(result->source.find("void") != std::string::npos);
}

TEST_CASE("ProgrammingEngine: JavaScript class generation") {
    NaturalLanguageEngine nlp; nlp.initialize();
    ProgrammingEngine pe; pe.initialize();
    auto result = pe.fromSpokenInstruction(nlp, "create class", TargetLanguage::JavaScript);
    REQUIRE(result.has_value());
    CHECK(result->source.find("class") != std::string::npos);
}

TEST_CASE("ProgrammingEngine: Java print statement") {
    NaturalLanguageEngine nlp; nlp.initialize();
    ProgrammingEngine pe; pe.initialize();
    auto result = pe.fromSpokenInstruction(nlp, "print hello", TargetLanguage::Java);
    REQUIRE(result.has_value());
    CHECK(result->source.find("System.out.println") != std::string::npos);
}
