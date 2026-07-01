#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "cmt_nexus/core/Types.hpp"
#include "cmt_nexus/core/EventBus.hpp"
#include "cmt_nexus/core/EngineCore.hpp"
#include <string>

using namespace cmt::core;

#define LANG_EQ(a,b) CHECK(static_cast<int>(a) == static_cast<int>(b))

TEST_CASE("Language::toString round-trips correctly") {
    CHECK(std::string(toString(Language::Zulu))      == "zu");
    CHECK(std::string(toString(Language::Xhosa))     == "xh");
    CHECK(std::string(toString(Language::Afrikaans)) == "af");
    CHECK(std::string(toString(Language::English))   == "en");
    CHECK(std::string(toString(Language::Unknown))   == "unknown");
}

TEST_CASE("languageFromCode resolves ISO codes") {
    LANG_EQ(languageFromCode("zu"),  Language::Zulu);
    LANG_EQ(languageFromCode("ZU"),  Language::Zulu);
    LANG_EQ(languageFromCode("xho"), Language::Xhosa);
    LANG_EQ(languageFromCode("af"),  Language::Afrikaans);
    LANG_EQ(languageFromCode("xyz"), Language::Unknown);
}

TEST_CASE("EventBus: publish reaches subscriber") {
    EventBus bus;
    int received = 0;
    bus.subscribe("test.event", [&](const std::any& p) {
        received = std::any_cast<int>(p);
    });
    bus.publish("test.event", 42);
    CHECK(received == 42);
}

TEST_CASE("EventBus: unsubscribe prevents further delivery") {
    EventBus bus;
    int count = 0;
    auto id = bus.subscribe("ping", [&](const std::any&) { ++count; });
    bus.publish("ping", 0);
    bus.unsubscribe("ping", id);
    bus.publish("ping", 0);
    CHECK(count == 1);
}

TEST_CASE("EventBus: multiple subscribers all receive") {
    EventBus bus;
    int a = 0, b = 0;
    bus.subscribe("ev", [&](const std::any&) { ++a; });
    bus.subscribe("ev", [&](const std::any&) { ++b; });
    bus.publish("ev", std::string("hello"));
    CHECK(a == 1);
    CHECK(b == 1);
}
