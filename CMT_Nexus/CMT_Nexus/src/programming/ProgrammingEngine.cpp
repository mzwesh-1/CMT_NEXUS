#include "cmt_nexus/programming/ProgrammingEngine.hpp"

#include <algorithm>
#include <sstream>
#include <unordered_map>

namespace cmt::programming {

using cmt::core::Status;
using cmt::core::ModuleState;
using cmt::nlp::NLUResult;
using cmt::nlp::Entity;

std::string_view toString(TargetLanguage lang) noexcept {
    switch (lang) {
        case TargetLanguage::Cpp: return "cpp";
        case TargetLanguage::Python: return "python";
        case TargetLanguage::Java: return "java";
        case TargetLanguage::JavaScript: return "javascript";
    }
    return "unknown";
}

namespace {

class CppGenerator final : public ICodeGenerator {
public:
    TargetLanguage language() const noexcept override { return TargetLanguage::Cpp; }
    GeneratedCode generate(const CodeConcept& c) const override {
        std::ostringstream out;
        switch (c.kind) {
            case ConceptKind::Function: {
                std::string ret = c.returnType.empty() ? "void" : c.returnType;
                out << ret << " " << (c.name.empty() ? "myFunction" : c.name) << "(";
                for (std::size_t i = 0; i < c.parameters.size(); ++i) {
                    out << "auto " << c.parameters[i];
                    if (i + 1 < c.parameters.size()) out << ", ";
                }
                out << ") {\n    // TODO: implement\n}\n";
                break;
            }
            case ConceptKind::Class:
                out << "class " << (c.name.empty() ? "MyClass" : c.name) << " {\npublic:\n};\n";
                break;
            case ConceptKind::Variable:
                out << "auto " << (c.name.empty() ? "value" : c.name)
                    << " = " << (c.valueExpression.empty() ? "0" : c.valueExpression) << ";\n";
                break;
            case ConceptKind::Loop:
                out << "for (auto& item : container) {\n    // TODO\n}\n";
                break;
            case ConceptKind::Conditional:
                out << "if (condition) {\n    // TODO\n}\n";
                break;
            case ConceptKind::PrintStatement:
                out << "std::cout << " << (c.valueExpression.empty() ? "\"\"" : c.valueExpression) << " << std::endl;\n";
                break;
            default:
                out << "// Unable to determine code structure\n";
        }
        return {out.str(), TargetLanguage::Cpp, true};
    }
};

class PythonGenerator final : public ICodeGenerator {
public:
    TargetLanguage language() const noexcept override { return TargetLanguage::Python; }
    GeneratedCode generate(const CodeConcept& c) const override {
        std::ostringstream out;
        switch (c.kind) {
            case ConceptKind::Function: {
                out << "def " << (c.name.empty() ? "my_function" : c.name) << "(";
                for (std::size_t i = 0; i < c.parameters.size(); ++i) {
                    out << c.parameters[i];
                    if (i + 1 < c.parameters.size()) out << ", ";
                }
                out << "):\n    pass\n";
                break;
            }
            case ConceptKind::Class:
                out << "class " << (c.name.empty() ? "MyClass" : c.name) << ":\n    pass\n";
                break;
            case ConceptKind::Variable:
                out << (c.name.empty() ? "value" : c.name) << " = "
                    << (c.valueExpression.empty() ? "None" : c.valueExpression) << "\n";
                break;
            case ConceptKind::Loop:
                out << "for item in container:\n    pass\n";
                break;
            case ConceptKind::Conditional:
                out << "if condition:\n    pass\n";
                break;
            case ConceptKind::PrintStatement:
                out << "print(" << (c.valueExpression.empty() ? "''" : c.valueExpression) << ")\n";
                break;
            default:
                out << "# Unable to determine code structure\n";
        }
        return {out.str(), TargetLanguage::Python, true};
    }
};

class JavaGenerator final : public ICodeGenerator {
public:
    TargetLanguage language() const noexcept override { return TargetLanguage::Java; }
    GeneratedCode generate(const CodeConcept& c) const override {
        std::ostringstream out;
        switch (c.kind) {
            case ConceptKind::Function: {
                std::string ret = c.returnType.empty() ? "void" : c.returnType;
                out << "public " << ret << " " << (c.name.empty() ? "myFunction" : c.name) << "(";
                for (std::size_t i = 0; i < c.parameters.size(); ++i) {
                    out << "Object " << c.parameters[i];
                    if (i + 1 < c.parameters.size()) out << ", ";
                }
                out << ") {\n    // TODO\n}\n";
                break;
            }
            case ConceptKind::Class:
                out << "public class " << (c.name.empty() ? "MyClass" : c.name) << " {\n}\n";
                break;
            case ConceptKind::Variable:
                out << "var " << (c.name.empty() ? "value" : c.name) << " = "
                    << (c.valueExpression.empty() ? "0" : c.valueExpression) << ";\n";
                break;
            case ConceptKind::Loop:
                out << "for (var item : container) {\n    // TODO\n}\n";
                break;
            case ConceptKind::Conditional:
                out << "if (condition) {\n    // TODO\n}\n";
                break;
            case ConceptKind::PrintStatement:
                out << "System.out.println(" << (c.valueExpression.empty() ? "\"\"" : c.valueExpression) << ");\n";
                break;
            default:
                out << "// Unable to determine code structure\n";
        }
        return {out.str(), TargetLanguage::Java, true};
    }
};

class JavaScriptGenerator final : public ICodeGenerator {
public:
    TargetLanguage language() const noexcept override { return TargetLanguage::JavaScript; }
    GeneratedCode generate(const CodeConcept& c) const override {
        std::ostringstream out;
        switch (c.kind) {
            case ConceptKind::Function: {
                out << "function " << (c.name.empty() ? "myFunction" : c.name) << "(";
                for (std::size_t i = 0; i < c.parameters.size(); ++i) {
                    out << c.parameters[i];
                    if (i + 1 < c.parameters.size()) out << ", ";
                }
                out << ") {\n  // TODO\n}\n";
                break;
            }
            case ConceptKind::Class:
                out << "class " << (c.name.empty() ? "MyClass" : c.name) << " {\n}\n";
                break;
            case ConceptKind::Variable:
                out << "let " << (c.name.empty() ? "value" : c.name) << " = "
                    << (c.valueExpression.empty() ? "null" : c.valueExpression) << ";\n";
                break;
            case ConceptKind::Loop:
                out << "for (const item of container) {\n  // TODO\n}\n";
                break;
            case ConceptKind::Conditional:
                out << "if (condition) {\n  // TODO\n}\n";
                break;
            case ConceptKind::PrintStatement:
                out << "console.log(" << (c.valueExpression.empty() ? "''" : c.valueExpression) << ");\n";
                break;
            default:
                out << "// Unable to determine code structure\n";
        }
        return {out.str(), TargetLanguage::JavaScript, true};
    }
};

ConceptKind kindFromIntent(const std::string& intentName) {
    static const std::unordered_map<std::string, ConceptKind> map = {
        {"create_function", ConceptKind::Function},
        {"create_class", ConceptKind::Class},
        {"create_variable", ConceptKind::Variable},
        {"create_loop", ConceptKind::Loop},
        {"create_conditional", ConceptKind::Conditional},
        {"print_statement", ConceptKind::PrintStatement},
    };
    auto it = map.find(intentName);
    return it != map.end() ? it->second : ConceptKind::Unknown;
}

} // namespace

struct ProgrammingEngine::Impl {
    std::unordered_map<TargetLanguage, std::shared_ptr<ICodeGenerator>> generators;

    void seed() {
        registerOne(std::make_shared<CppGenerator>());
        registerOne(std::make_shared<PythonGenerator>());
        registerOne(std::make_shared<JavaGenerator>());
        registerOne(std::make_shared<JavaScriptGenerator>());
    }
    void registerOne(std::shared_ptr<ICodeGenerator> g) {
        generators[g->language()] = std::move(g);
    }
};

ProgrammingEngine::ProgrammingEngine() : impl_(std::make_unique<Impl>()) {
    impl_->seed();
}
ProgrammingEngine::~ProgrammingEngine() = default;

Status ProgrammingEngine::initialize() {
    state_ = ModuleState::Initialized;
    return Status::success();
}

void ProgrammingEngine::registerGenerator(std::shared_ptr<ICodeGenerator> generator) {
    impl_->generators[generator->language()] = std::move(generator);
}

std::optional<CodeConcept> ProgrammingEngine::interpret(const NLUResult& nlu) const {
    ConceptKind kind = kindFromIntent(nlu.intent.name);
    if (kind == ConceptKind::Unknown) return std::nullopt;

    CodeConcept concept_;
    concept_.kind = kind;

    // Pull a name from an IDENTIFIER entity if present, else from intent slots.
    for (auto& e : nlu.entities) {
        if (e.type == "IDENTIFIER" && concept_.name.empty()) concept_.name = e.text;
        if (e.type == "FILENAME") concept_.attributes["filename"] = e.text;
        if (e.type == "NUMBER") concept_.valueExpression = e.text;
    }
    if (auto it = nlu.intent.slots.find("name"); it != nlu.intent.slots.end()) {
        concept_.name = it->second;
    }
    if (auto it = nlu.intent.slots.find("value"); it != nlu.intent.slots.end()) {
        concept_.valueExpression = it->second;
    }
    return concept_;
}

GeneratedCode ProgrammingEngine::generate(const CodeConcept& concept_, TargetLanguage target) const {
    auto it = impl_->generators.find(target);
    if (it == impl_->generators.end()) {
        return GeneratedCode{"// No generator registered for this target language\n", target, false};
    }
    return it->second->generate(concept_);
}

std::optional<GeneratedCode> ProgrammingEngine::fromSpokenInstruction(
    const cmt::nlp::NaturalLanguageEngine& nlp,
    std::string_view canonicalInstruction,
    TargetLanguage target) const {
    auto nlu = nlp.analyze(canonicalInstruction);
    auto concept_ = interpret(nlu);
    if (!concept_) return std::nullopt;
    return generate(*concept_, target);
}

} // namespace cmt::programming
