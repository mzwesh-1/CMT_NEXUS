#include "doctest.h"
#include "cmt_nexus/code_intelligence/CodeIntelligence.hpp"

using namespace cmt::code_intelligence;
using cmt::programming::CodeConcept;
using cmt::programming::ConceptKind;

TEST_CASE("CodeIntelligence builds Function tree correctly") {
    CodeIntelligence ci; ci.initialize();
    CodeConcept c; c.kind = ConceptKind::Function; c.name = "greet"; c.parameters = {"name"};
    auto tree = ci.buildTree(c);
    CHECK(tree.type == "Function");
    CHECK(tree.value == "greet");
    bool hasParams = false;
    for (auto& ch : tree.children) if (ch.type == "ParamList") hasParams = true;
    CHECK(hasParams);
}

TEST_CASE("CodeIntelligence validates balanced braces") {
    CodeIntelligence ci; ci.initialize();
    CHECK(ci.validate("void f() { return; }").valid);
    CHECK(!ci.validate("void f() { return; ").valid);
    CHECK(!ci.validate("void f() } return; {").valid);
}

TEST_CASE("CodeIntelligence rejects empty source") {
    CodeIntelligence ci; ci.initialize();
    CHECK(!ci.validate("").valid);
    CHECK(!ci.validate("   ").valid);
}
