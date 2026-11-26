#include "CCTriggerAudioReverb.h"
#include "Gff4/RootedFile.h" // verified class header (tools/adopt.py)
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "Gff4/TypeWord.h"
#include "EffectsHolder.h"
#include <list>

namespace std
{
template <> basic_string<wchar_t>::~basic_string();
}
class Attr38
{
public:
    virtual ~Attr38();
    int pad[0xD];
};
namespace Core
{
template <class T> struct ListBase {
    void ListRemoveValue(const T* value);
};
}
class SEffectsHolderBase
{
public:
    virtual ~SEffectsHolderBase();
    int pad[0x3D0 / 4 - 1];
};

// These headers carry independent, incompatible legacy support declarations.
namespace EffectDeclarations
{
namespace Gff4
{
    using ::Gff4::TypeWord;
}
}
template <> __declspec(noinline) std::basic_string<wchar_t>::basic_string();

// the exe calls this out of line
namespace std
{
template <> void list<unsigned int>::push_back(const unsigned int& value);
}
class SoundManager
{
public:
    static void* Get();
    void SetReverbPreset(void* nameWString, float unused, float time);
};

// From src/Audio/0x0079B010_CCTriggerAudioReverb_GetDataClass.cpp
// FUNCTION: 0x0079B010
int CCTriggerAudioReverb::GetDataClass()
{
    return s_dataClass;
}

// From src/Audio/0x0079BBF0_CCTriggerAudioReverb_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void* registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = ((Gff4::RootedFile*)registry)->AddTemplate(&buf);
}

// From src/Audio/0x0079AF50_CCTriggerAudioReverb_CCTriggerAudioReverb.cpp
// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    CCArea* area = this->GetArea();
    if (area != 0) {
        unsigned int v = CGameObject_data.Get();
        ((Core::ListBase<unsigned int>*)((char*)area + 0x12c))->ListRemoveValue(&v);
    }
}

// From src/Audio/0x0079B340_CCTriggerAudioReverb_CCTriggerAudioReverb.cpp
// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb()
{
    priority = 0;
}

// From src/Audio/0x0079B3D0_CCTriggerAudioReverb_OnEnter.cpp
// FUNCTION: 0x0079B3D0
void CCTriggerAudioReverb::OnEnter(bool controlled)
{
    if (controlled) {
        float time = -1.0f;
        float unused = 0.0f;
        ((SoundManager*)SoundManager::Get())->SetReverbPreset(&this->reverbString, unused, time);
        CCArea* area = this->GetArea();
        if (area != 0) {
            unsigned int v = this->CGameObject_data.Get();
            ((std::list<unsigned int>*)((char*)area + 0x12c))->push_back(v);
        }
    }
}
