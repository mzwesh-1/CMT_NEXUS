#!/usr/bin/env python3
"""
CMT_Nexus — Full pipeline demo in Python
African-language utterances → translated → NLU → code generated
"""
import cmt_core

utterances = [
    ("yakha umsebenzi",  cmt_core.Language.Zulu),
    ("skep funksie",     cmt_core.Language.Afrikaans),
    ("etsa mosebetsi",   cmt_core.Language.Sesotho),
    ("create a class",   cmt_core.Language.English),
]

translator = cmt_core.TranslationEngine(); translator.initialize()
nlp        = cmt_core.NaturalLanguageEngine(); nlp.initialize()
programmer = cmt_core.ProgrammingEngine(); programmer.initialize()

for text, source_lang in utterances:
    print(f"\n──────────────────────────────")
    print(f"  Input ({source_lang}): {text}")

    req = cmt_core.TranslationRequest()
    req.text   = text
    req.from_  = source_lang
    req.to     = cmt_core.Language.English
    req.domain = cmt_core.TranslationDomain.Programming
    tr = translator.translate(req)
    print(f"  Translated: {tr.text}")

    nlu = nlp.analyze(tr.text)
    print(f"  Intent: {nlu.intent.name}")

    code = programmer.from_spoken_instruction(nlp, tr.text, cmt_core.TargetLanguage.Python)
    if code:
        print(f"  Python:\n    " + code.source.replace("\n", "\n    "))
