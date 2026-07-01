include(FetchContent)
FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        v2.4.11
)
FetchContent_MakeAvailable(doctest)

add_executable(cmt_tests
    test_core.cpp
    test_language.cpp
    test_nlp.cpp
    test_translation.cpp
    test_programming.cpp
    test_code_intelligence.cpp
    test_pipeline.cpp
)
target_link_libraries(cmt_tests PRIVATE cmt_nexus doctest::doctest)
target_include_directories(cmt_tests PRIVATE ${doctest_SOURCE_DIR}/doctest)

add_test(NAME CMTTests COMMAND cmt_tests)
