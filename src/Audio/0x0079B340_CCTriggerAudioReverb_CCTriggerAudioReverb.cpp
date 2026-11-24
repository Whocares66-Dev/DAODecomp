#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// These headers carry independent, incompatible legacy support declarations.
#include "Gff4/TypeWord.h"
#include "CCTriggerAudioReverb.h"
namespace EffectDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string();


// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb() { priority = 0; }
