// The original translation unit of the object 0x0079BA40..0x0079BDA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "CCTrigger.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include <math.h>
#include <xmmintrin.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "ResRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "Gff4/Template.h"

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).

// By-value construction preserves the temporary and its cleanup at the
// assignment.

#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include <windows.h>

// Identical body folded by /OPT:ICF into CCTriggerTrap::LoadFromStruct (0x0079A9B0).
int CCTriggerAreaTransition::LoadFromStruct(void *saveStruct)
{
    if (*(int *)saveStruct != 0)
    {
        CCTrigger::LoadFromStruct(saveStruct);
        return 1;
    }
    return 0;
}

#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.

static __forceinline float LengthXYZ(const Math::Vector4f &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"
#include "SoundManager.h"
#include "ECStack.h"
#include <list>

// The executable calls these out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void *registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&b);
}

// From src/World/0x0079BAD0_CCTriggerTrap_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(void *registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&t);
}

// From src/World/0x0079BB60_CCTriggerAreaTransition_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BB60
void __cdecl CCTriggerAreaTransition::RegisterSaveStruct(void *registry)
{
    Gff4::Template fr(0x54415254);
    CCTriggerAreaTransition::DefineSaveStruct(&fr, registry);
    CCTriggerAreaTransition::s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}

int CCTriggerAreaTransition::s_saveTemplate;

// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void *registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&buf);
}

// From src/Audio/0x0079BC80_CCTriggerAudioMusicVolume_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BC80
void __cdecl CCTriggerAudioMusicVolume::RegisterSaveStruct(void *registry)
{
    Gff4::Template fr(0x4d415254);
    CCTriggerAudioMusicVolume::DefineSaveStruct(&fr, registry);
    s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&fr);
}

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void *registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&buf);
}
