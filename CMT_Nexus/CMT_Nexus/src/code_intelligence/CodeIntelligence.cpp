#include "cmt_nexus/code_intelligence/CodeIntelligence.hpp"

#include <stack>

namespace cmt::code_intelligence {

using cmt::core::Status;
using cmt::core::ModuleState;
using cmt::programming::CodeConcept;
using cmt::programming::ConceptKind;

CodeIntelligence::CodeIntelligence() = default;
CodeIntelligence::~CodeIntelligence() = default;

Status CodeIntelligence::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}

SyntaxNode CodeIntelligence::buildTree(const CodeConcept& c) const {
    SyntaxNode root;
    switch (c.kind) {
        case ConceptKind::Function: {
            root.type = "Function";
            root.value = c.name;
            SyntaxNode params{"ParamList", "", {}};
            for (auto& p : c.parameters) params.children.push_back({"Param", p, {}});
            root.children.push_back(std::move(params));
            root.children.push_back({"ReturnType", c.returnType, {}});
            root.children.push_back({"Block", "", {}});
            break;
        }
        case ConceptKind::Class:
            root.type = "Class";
            root.value = c.name;
            root.children.push_back({"Block", "", {}});
            break;
        case ConceptKind::Variable:
            root.type = "VariableDecl";
            root.value = c.name;
            root.children.push_back({"Initializer", c.valueExpression, {}});
            break;
        case ConceptKind::Loop:
            root.type = "Loop";
            root.children.push_back({"Block", "", {}});
            break;
        case ConceptKind::Conditional:
            root.type = "Conditional";
            root.children.push_back({"Condition", "", {}});
            root.children.push_back({"Block", "", {}});
            break;
        case ConceptKind::PrintStatement:
            root.type = "PrintStatement";
            root.children.push_back({"Argument", c.valueExpression, {}});
            break;
        default:
            root.type = "Unknown";
    }
    return root;
}

ValidationResult CodeIntelligence::validate(const std::string& source) const {
    ValidationResult result;
    std::stack<char> brackets;
    static const std::string openers = "([{";
    static const std::string closers = ")]}";

    for (char ch : source) {
        if (openers.find(ch) != std::string::npos) {
            brackets.push(ch);
        } else if (closers.find(ch) != std::string::npos) {
            if (brackets.empty()) {
                result.valid = false;
                result.issues.push_back({"Unmatched closing bracket", true});
                continue;
            }
            char open = brackets.top();
            brackets.pop();
            bool matches = (open == '(' && ch == ')') ||
                            (open == '[' && ch == ']') ||
                            (open == '{' && ch == '}');
            if (!matches) {
                result.valid = false;
                result.issues.push_back({"Mismatched bracket pair", true});
            }
        }
    }
    if (!brackets.empty()) {
        result.valid = false;
        result.issues.push_back({"Unclosed bracket(s) at end of source", true});
    }
    if (source.find_first_not_of(" \t\r\n") == std::string::npos) {
        result.valid = false;
        result.issues.push_back({"Generated source is empty", true});
    }
    return result;
}

} // namespace cmt::code_intelligence
