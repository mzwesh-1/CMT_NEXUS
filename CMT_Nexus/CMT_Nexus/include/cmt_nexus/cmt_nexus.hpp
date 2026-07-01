#pragma once
//
// CMT_Nexus — single-include convenience header.
// Include this to get every engine module's public API.
// For compile-time speed in large projects, prefer including only the
// specific module headers you need.
//
#include "cmt_nexus/core/Module.hpp"
#include "cmt_nexus/core/EventBus.hpp"
#include "cmt_nexus/core/EngineCore.hpp"
#include "cmt_nexus/core/Types.hpp"
#include "cmt_nexus/speech/SpeechEngine.hpp"
#include "cmt_nexus/language/LanguageEngine.hpp"
#include "cmt_nexus/nlp/NaturalLanguageEngine.hpp"
#include "cmt_nexus/translation/TranslationEngine.hpp"
#include "cmt_nexus/programming/ProgrammingEngine.hpp"
#include "cmt_nexus/code_intelligence/CodeIntelligence.hpp"
#include "cmt_nexus/voice/VoiceEngine.hpp"
#include "cmt_nexus/vision/VisionEngine.hpp"
#include "cmt_nexus/ai/AIEngine.hpp"
#include "cmt_nexus/networking/NetworkingEngine.hpp"
