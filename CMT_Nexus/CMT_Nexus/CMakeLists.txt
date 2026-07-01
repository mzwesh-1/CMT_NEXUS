cmake_minimum_required(VERSION 3.20)
project(CMT_Nexus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── compiler warnings ──────────────────────────────────────────────────
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()

# ── options ────────────────────────────────────────────────────────────
option(CMT_BUILD_TESTS    "Build unit tests"           ON)
option(CMT_BUILD_EXAMPLES "Build example binaries"     ON)
option(CMT_BUILD_PYTHON   "Build Python bindings (requires pybind11)" OFF)

# ── core shared library ────────────────────────────────────────────────
file(GLOB_RECURSE CMT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(cmt_nexus SHARED ${CMT_SOURCES})

target_include_directories(cmt_nexus
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Threads required for EventBus mutex + worker threads in SpeechEngine.
find_package(Threads REQUIRED)
target_link_libraries(cmt_nexus PUBLIC Threads::Threads)

set_target_properties(cmt_nexus PROPERTIES
    VERSION   ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

# ── tests ──────────────────────────────────────────────────────────────
if(CMT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ── examples ───────────────────────────────────────────────────────────
if(CMT_BUILD_EXAMPLES)
    add_subdirectory(examples/cpp)
endif()

# ── Python bindings ────────────────────────────────────────────────────
if(CMT_BUILD_PYTHON)
    find_package(pybind11 REQUIRED)
    add_subdirectory(bindings/python)
endif()

# ── install rules ──────────────────────────────────────────────────────
install(TARGETS cmt_nexus EXPORT CMTNexusTargets
    LIBRARY  DESTINATION lib
    ARCHIVE  DESTINATION lib
    RUNTIME  DESTINATION bin
)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT CMTNexusTargets
    FILE      CMTNexusTargets.cmake
    NAMESPACE cmt::
    DESTINATION lib/cmake/cmt_nexus
)
