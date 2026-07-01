#pragma once
//
// CMT_Nexus :: code_intelligence/CodeIntelligence.hpp
//
// Builds a lightweight, language-agnostic syntax tree over a CodeConcept
// (or raw generated code) and validates structural correctness before
// code is handed back to the caller. Kept intentionally separate from
// ProgrammingEngine: ProgrammingEngine decides *what* to build,
// CodeIntelligence reasons about *structure and correctness*.
//

#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/programming/ProgrammingEngine.hpp"

#include <memory>
#include <string>
#include <vector>

namespace cmt::code_intelligence {

struct SyntaxNode {
    std::string type;                 // "Function", "Block", "Param", "Statement", ...
    std::string value;                // identifier/literal text, if leaf
    std::vector<SyntaxNode> children;
};

struct ValidationIssue {
    std::string message;
    bool fatal{false};
};

struct ValidationResult {
    bool valid{true};
    std::vector<ValidationIssue> issues;
};

class CodeIntelligence final : public cmt::core::IModule {
public:
    CodeIntelligence();
    ~CodeIntelligence() override;

    std::string_view name() const noexcept override { return "code_intelligence"; }
    std::string_view version() const noexcept override { return "0.1.0"; }
    cmt::core::Status initialize() override;
    cmt::core::ModuleState state() const noexcept override { return state_; }

    // Builds a simplified syntax tree directly from a CodeConcept
    // (structure-preserving, language-agnostic — built before any
    // target-language text is even generated).
    SyntaxNode buildTree(const cmt::programming::CodeConcept& concept_) const;

    // Basic structural validation of generated source: balanced braces/
    // parens/brackets and non-empty body. Catches generator bugs and
    // malformed AI-assisted output before it reaches the user.
    ValidationResult validate(const std::string& source) const;

private:
    cmt::core::ModuleState state_{cmt::core::ModuleState::Unloaded};
};

} // namespace cmt::code_intelligence
