#!/usr/bin/env python3
"""
CMT_Nexus Python API demo
Run after building with -DCMT_BUILD_PYTHON=ON and installing / adding the
.so to PYTHONPATH.
"""
import sys, os
# If running from build dir: sys.path.insert(0, "build/bindings/python")
import cmt_core

print("=== CMT_Nexus Python Demo ===\n")

# ── Language Engine ───────────────────────────────────────────────────
lang = cmt_core.LanguageEngine()
lang.initialize()

r = lang.detect("sawubona ngiyabonga")
print(f"Detected: {r.primary}  confidence={r.confidence:.2f}")

# ── Translation Engine ────────────────────────────────────────────────
translator = cmt_core.TranslationEngine()
translator.initialize()

req = cmt_core.TranslationRequest()
req.text   = "yakha umsebenzi"
req.from_  = cmt_core.Language.Zulu
req.to     = cmt_core.Language.English
req.domain = cmt_core.TranslationDomain.Programming

result = translator.translate(req)
print(f"Translated: '{result.text}'  confidence={result.confidence:.2f}")

# ── NLU ───────────────────────────────────────────────────────────────
nlp = cmt_core.NaturalLanguageEngine()
nlp.initialize()

nlu = nlp.analyze(result.text)
print(f"Intent: {nlu.intent.name}  confidence={nlu.intent.confidence:.2f}")

# ── Programming Engine ────────────────────────────────────────────────
programmer = cmt_core.ProgrammingEngine()
programmer.initialize()

for lang_target in [cmt_core.TargetLanguage.Python,
                     cmt_core.TargetLanguage.Cpp,
                     cmt_core.TargetLanguage.Java]:
    code = programmer.from_spoken_instruction(nlp, result.text, lang_target)
    if code:
        print(f"\n── {lang_target} ──")
        print(code.source)
