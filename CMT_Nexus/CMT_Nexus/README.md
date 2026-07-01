# CMT_Nexus

**The foundational C++20 engine for African-language computing.**

CMT_Nexus is not an application. It is a reusable, modular systems engine that other products (CMT_Voice, robotics, automotive, AI assistants, healthcare, education) build upon.

---

## Quick Start

### Prerequisites
| Tool | Minimum Version |
|------|----------------|
| CMake | 3.20 |
| C++ compiler | GCC 11 / Clang 14 / MSVC 2022 |
| Python (optional) | 3.9+ with pybind11 |

### Build (Linux / macOS)
```bash
git clone <repo>
cd CMT_Nexus
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

### Build (Windows)
```powershell
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
```

### Run the demos
```bash
./build/examples/cpp/demo_basic
./build/examples/cpp/demo_pipeline
./build/examples/cpp/demo_language
```

### Run tests
```bash
cd build && ctest --output-on-failure
```

### Python bindings (optional)
```bash
cmake -S . -B build -DCMT_BUILD_PYTHON=ON
cmake --build build -j$(nproc)
# Add build/bindings/python to PYTHONPATH, then:
python examples/python/demo_basic.py
```

---

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                        CMT_Nexus Engine                      │
│                                                              │
│  SpeechEngine   LanguageEngine   NaturalLanguageEngine       │
│  TranslationEngine               ProgrammingEngine           │
│  CodeIntelligence  VoiceEngine   VisionEngine                │
│  AIEngine          NetworkingEngine                          │
│                                                              │
│  ─────────── core layer ────────────────────────────────     │
│  IModule  EventBus  EngineCore  Types                        │
└─────────────────────────────────────────────────────────────┘
```

Every module:
- Implements `cmt::core::IModule` (name, version, initialize, start, stop, state)
- Communicates cross-module only through `EventBus` or explicit injected interfaces
- Has zero knowledge of the application that hosts it
- Is independently constructible, usable, and testable

---

## Supported Languages (v0.1)

All 11 official South African languages:

| Code | Language |
|------|----------|
| `en` | English |
| `af` | Afrikaans |
| `zu` | isiZulu |
| `xh` | isiXhosa |
| `st` | Sesotho |
| `tn` | Setswana |
| `nso` | Sepedi (Northern Sotho) |
| `ts` | Xitsonga |
| `ve` | Tshivenda |
| `ss` | siSwati |
| `nr` | isiNdebele |

---

## C++ API

```cpp
#include "cmt_nexus/cmt_nexus.hpp"

// Every module is standalone — construct only what you need.
cmt::language::LanguageEngine      language;
cmt::translation::TranslationEngine translator;
cmt::nlp::NaturalLanguageEngine    nlp;
cmt::programming::ProgrammingEngine programmer;
cmt::code_intelligence::CodeIntelligence ci;
cmt::speech::SpeechEngine         speech;
cmt::voice::VoiceEngine           voice;
cmt::vision::VisionEngine         vision;
cmt::ai::AIEngine                 ai;
cmt::networking::NetworkingEngine  networking;

// Init
language.initialize();
translator.initialize();
nlp.initialize();
programmer.initialize();

// Zulu spoken instruction → Python code
cmt::translation::TranslationRequest req;
req.text   = "yakha umsebenzi";
req.from   = cmt::core::Language::Zulu;
req.to     = cmt::core::Language::English;
req.domain = cmt::translation::Domain::Programming;

auto translated = translator.translate(req);  // "create a function"
auto code = programmer.fromSpokenInstruction(
    nlp, translated.text, cmt::programming::TargetLanguage::Python);

// code->source == "def my_function():\n    pass\n"
```

## Python API

```python
import cmt_core

lang = cmt_core.LanguageEngine()
lang.initialize()
r = lang.detect("sawubona ngiyabonga")   # → Language.Zulu

translator = cmt_core.TranslationEngine()
translator.initialize()
req = cmt_core.TranslationRequest()
req.text, req.from_, req.to = "yakha umsebenzi", cmt_core.Language.Zulu, cmt_core.Language.English
req.domain = cmt_core.TranslationDomain.Programming
tr = translator.translate(req)   # tr.text == "create a function"
```

---

## Module Responsibilities

| Module | Responsibility |
|--------|---------------|
| `SpeechEngine` | Microphone input, VAD, noise reduction, audio streaming |
| `LanguageEngine` | Language ID (trigram model + pluggable AI backend) |
| `NaturalLanguageEngine` | Tokenization, intent recognition, entity extraction |
| `TranslationEngine` | Bidirectional translation, programming-domain phrases |
| `ProgrammingEngine` | Intent → CodeConcept → source code (C++/Python/Java/JS + extensible) |
| `CodeIntelligence` | AST construction, bracket/structure validation |
| `VoiceEngine` | Text-to-speech with pluggable backend |
| `VisionEngine` | OCR, object detection with pluggable backend |
| `AIEngine` | Model loading, CPU/GPU inference, model management |
| `NetworkingEngine` | REST, WebSocket with pluggable HTTP/WS backends |

---

## Extending the Engine

**Add a new target programming language:**
```cpp
class SwiftGenerator : public cmt::programming::ICodeGenerator {
    cmt::programming::TargetLanguage language() const noexcept override { ... }
    cmt::programming::GeneratedCode generate(const CodeConcept& c) const override { ... }
};
programmer.registerGenerator(std::make_shared<SwiftGenerator>());
```

**Add a new intent rule:**
```cpp
nlp.registerIntentRule("create_test", [](auto& tokens, auto& intent) {
    for (auto& t : tokens) if (t.text == "test") { intent.name = "create_test"; return true; }
    return false;
});
```

**Swap in an AI-backed translation provider:**
```cpp
translator.setProvider(std::make_shared<MyNeuralTranslator>());
```

**Inject an audio backend (e.g. for embedded):**
```cpp
speech.setBackend(std::make_shared<MyDspBackend>());
```

---

## Long-Term Vision

CMT_Nexus is the infrastructure layer powering:
- **CMT_Voice** — African-language voice coding assistant
- **Robotics** — Natural language robot command interfaces
- **Automotive** — In-vehicle African-language voice control
- **Education** — Mother-tongue programming education
- **Healthcare** — Patient-facing systems in local languages
- **Government** — Public services in all 11 official languages
- **AI Assistants** — Culturally grounded AI for African markets

---

## License
Apache 2.0 — see LICENSE file.
