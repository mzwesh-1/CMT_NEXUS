#pragma once
//
// CMT_Nexus :: programming/ProgrammingEngine.hpp
//
// Converts a recognized Intent (from NaturalLanguageEngine, typically
// after the TranslationEngine has normalized an African-language
// instruction into canonical English programming phrasing) into a
// CodeConcept — a structured, language-agnostic representation of "what
// to build" — and then renders that concept into real source code for a
// chosen target programming language via pluggable ICodeGenerator
// backends. New target languages are added by registering a generator;
// the engine core never special-cases a specific language.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace cmt::programming {

enum class TargetLanguage { Cpp, Python, Java, JavaScript };

std::string_view toString(TargetLanguage lang) noexcept;

enum class ConceptKind {
    Function, Class, Variable, Loop, Conditional, PrintStatement, Unknown
};

// Language-agnostic intermediate representation of a programming intent.
// CodeIntelligence and the per-language generators both operate on this
// shape, which keeps the two concerns ("understand what's wanted" and
// "render it correctly for language X") decoupled.
struct CodeConcept {
    ConceptKind kind{ConceptKind::Unknown};
    std::string name;                          // function/class/var name
    std::vector<std::string> parameters;        // function parameters
    std::string returnType;                     // optional, may be empty
    std::string valueExpression;                // for variables / print args
    std::unordered_map<std::string, std::string> attributes; // free-form extras
};

struct GeneratedCode {
    std::string source;
    TargetLanguage language{TargetLanguage::Cpp};
    bool syntaxValid{true};
};

// Pluggable per-language backend. Adding "future programming languages"
// (per the design brief) means writing one small class implementing this
// interface and registering it — no engine-core changes required.
class ICodeGenerator {
public:
    virtual ~ICodeGenerator() = default;
    virtual TargetLanguage language() const noexcept = 0;
    virtual GeneratedCode generate(const CodeConcept& concept_) const = 0;
};

class ProgrammingEngine final : public cmt::core::IModule {
public:
    ProgrammingEngine();
    ~ProgrammingEngine() override;

    std::string_view name() const noexcept override { return "programming_engine"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    // Builds a CodeConcept from an NLU intent (already in canonical
    // English programming phrasing, e.g. post-TranslationEngine).
    std::optional<CodeConcept> interpret(const cmt::nlp::NLUResult& nlu) const;

    GeneratedCode generate(const CodeConcept& concept_, TargetLanguage target) const;

    // Convenience: interpret + generate in one call.
    std::optional<GeneratedCode> fromSpokenInstruction(
        const cmt::nlp::NaturalLanguageEngine& nlp,
        std::string_view canonicalInstruction,
        TargetLanguage target) const;

    void registerGenerator(std::shared_ptr<ICodeGenerator> generator);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::programming
