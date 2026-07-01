//
// CMT_Nexus Python Bindings
// Exposes the full engine API to Python via pybind11.
// Usage (after building):
//   import cmt_core
//   lang = cmt_core.LanguageEngine()
//   lang.initialize()
//   r = lang.detect("sawubona ngiyabonga")
//   print(r.primary, r.confidence)
//
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "cmt_nexus/cmt_nexus.hpp"

namespace py = pybind11;
using namespace cmt;

PYBIND11_MODULE(cmt_core, m) {
    m.doc() = "CMT_Nexus — African-language computing engine";

    // ── core::Language ────────────────────────────────────────────────
    py::enum_<core::Language>(m, "Language")
        .value("Unknown",   core::Language::Unknown)
        .value("English",   core::Language::English)
        .value("Afrikaans", core::Language::Afrikaans)
        .value("Zulu",      core::Language::Zulu)
        .value("Xhosa",     core::Language::Xhosa)
        .value("Sesotho",   core::Language::Sesotho)
        .value("Setswana",  core::Language::Setswana)
        .value("Sepedi",    core::Language::Sepedi)
        .value("Tsonga",    core::Language::Tsonga)
        .value("Venda",     core::Language::Venda)
        .value("Swati",     core::Language::Swati)
        .value("Ndebele",   core::Language::Ndebele)
        .export_values();

    py::class_<core::Status>(m, "Status")
        .def_readonly("ok",      &core::Status::ok)
        .def_readonly("message", &core::Status::message);

    py::class_<core::LanguageScore>(m, "LanguageScore")
        .def_readonly("language",   &core::LanguageScore::language)
        .def_readonly("confidence", &core::LanguageScore::confidence);

    // ── LanguageEngine ────────────────────────────────────────────────
    py::class_<language::LanguageDetectionResult>(m, "LanguageDetectionResult")
        .def_readonly("primary",    &language::LanguageDetectionResult::primary)
        .def_readonly("confidence", &language::LanguageDetectionResult::confidence)
        .def_readonly("ranked",     &language::LanguageDetectionResult::ranked);

    py::class_<language::LanguageEngine>(m, "LanguageEngine")
        .def(py::init<>())
        .def("initialize",         &language::LanguageEngine::initialize)
        .def("detect",             &language::LanguageEngine::detect)
        .def("detect_segments",    &language::LanguageEngine::detectSegments)
        .def("load_lexicons",      &language::LanguageEngine::loadLexicons);

    // ── TranslationEngine ─────────────────────────────────────────────
    py::enum_<translation::Domain>(m, "TranslationDomain")
        .value("General",     translation::Domain::General)
        .value("Programming", translation::Domain::Programming);

    py::class_<translation::TranslationRequest>(m, "TranslationRequest")
        .def(py::init<>())
        .def_readwrite("text",    &translation::TranslationRequest::text)
        .def_readwrite("from_",   &translation::TranslationRequest::from)
        .def_readwrite("to",      &translation::TranslationRequest::to)
        .def_readwrite("domain",  &translation::TranslationRequest::domain)
        .def_readwrite("context", &translation::TranslationRequest::context);

    py::class_<translation::TranslationResult>(m, "TranslationResult")
        .def_readonly("text",         &translation::TranslationResult::text)
        .def_readonly("confidence",   &translation::TranslationResult::confidence)
        .def_readonly("used_fallback",&translation::TranslationResult::usedFallback);

    py::class_<translation::TranslationEngine>(m, "TranslationEngine")
        .def(py::init<>())
        .def("initialize", &translation::TranslationEngine::initialize)
        .def("translate",  &translation::TranslationEngine::translate)
        .def("add_phrase", &translation::TranslationEngine::addPhrase);

    // ── NLU ───────────────────────────────────────────────────────────
    py::class_<nlp::Intent>(m, "Intent")
        .def_readonly("name",       &nlp::Intent::name)
        .def_readonly("confidence", &nlp::Intent::confidence)
        .def_readonly("slots",      &nlp::Intent::slots);

    py::class_<nlp::Entity>(m, "Entity")
        .def_readonly("type",       &nlp::Entity::type)
        .def_readonly("text",       &nlp::Entity::text)
        .def_readonly("confidence", &nlp::Entity::confidence);

    py::class_<nlp::NLUResult>(m, "NLUResult")
        .def_readonly("intent",   &nlp::NLUResult::intent)
        .def_readonly("entities", &nlp::NLUResult::entities);

    py::class_<nlp::NaturalLanguageEngine>(m, "NaturalLanguageEngine")
        .def(py::init<>())
        .def("initialize", &nlp::NaturalLanguageEngine::initialize)
        .def("analyze",    &nlp::NaturalLanguageEngine::analyze);

    // ── ProgrammingEngine ─────────────────────────────────────────────
    py::enum_<programming::TargetLanguage>(m, "TargetLanguage")
        .value("Cpp",        programming::TargetLanguage::Cpp)
        .value("Python",     programming::TargetLanguage::Python)
        .value("Java",       programming::TargetLanguage::Java)
        .value("JavaScript", programming::TargetLanguage::JavaScript);

    py::class_<programming::GeneratedCode>(m, "GeneratedCode")
        .def_readonly("source",       &programming::GeneratedCode::source)
        .def_readonly("syntax_valid", &programming::GeneratedCode::syntaxValid);

    py::class_<programming::ProgrammingEngine>(m, "ProgrammingEngine")
        .def(py::init<>())
        .def("initialize", &programming::ProgrammingEngine::initialize)
        .def("generate",   &programming::ProgrammingEngine::generate)
        .def("from_spoken_instruction",
             [](programming::ProgrammingEngine& self,
                nlp::NaturalLanguageEngine& nlp,
                const std::string& instruction,
                programming::TargetLanguage tl) {
                 return self.fromSpokenInstruction(nlp, instruction, tl);
             });
}
