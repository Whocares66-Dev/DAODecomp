// The original translation unit of the object 0x0079B840..0x0079BA40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

#include <windows.h>
#include "SmartData/Attribute.h"
#include "CGameObject.h"

int CCTriggerTrap::s_saveTemplate;

#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include <intrin.h>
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

#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"

// FUNCTION: 0x0079B840
void CCTrigger::DefineSaveStruct(void *templ, void *registry)
{
    CCObject::SaveSchema_IdTagPosition(templ, (int)registry);
    CCObject::SaveSchema_Orientation(templ, (int)registry);
    CCObject::SaveSchema_TemplateResRef(templ, (int)registry);
    CCObject::SaveSchema_Active(templ, (int)registry);
    SaveSchema::AddObjectEventScriptField(templ, registry);
    SaveSchema::AddCommandListAndActionQueueFields((Gff4::Template *)templ, registry);
    CCObject::SaveSchema_ScriptVarTable(templ, (int)registry);
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*SaveFieldMethod)(unsigned int, Gff4::FieldType);
    SaveFieldMethod addField = reinterpret_cast<SaveFieldMethod>(static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template *)templ)->*addField)(0x3ef0, Gff4::FieldType(5));
    (((Gff4::Template *)templ)->*addField)(0x3ee5, Gff4::FieldType(0x8000000a));
}

// From src/World/0x0079B8B0_CCTriggerTrap_DefineSaveStruct.cpp
// FUNCTION: 0x0079B8B0
void CCTriggerTrap::DefineSaveStruct(void *templ, void *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    Gff4::Template *t = (Gff4::Template *)templ;
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddFieldArgumentMethod)(unsigned int, Gff4::FieldType);
    AddFieldArgumentMethod addField =
        reinterpret_cast<AddFieldArgumentMethod>(static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (t->*addField)(0x3ee7, Gff4::FieldType(0));
    (t->*addField)(0x3ee8, Gff4::FieldType(0));
    (t->*addField)(0x3ee9, Gff4::FieldType(5));
    (t->*addField)(0x3eea, Gff4::FieldType(5));
    (t->*addField)(0x3eeb, Gff4::FieldType(5));
}

// From src/World/0x0079B930_CCTriggerAreaTransition_DefineSaveStruct.cpp
// FUNCTION: 0x0079B930
void __cdecl CCTriggerAreaTransition::DefineSaveStruct(void *templ, void *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    static_cast<Gff4::Template *>(templ)->AddField(0x3eee, Gff4::FieldType(5));
}

// From src/Audio/0x0079B960_CCTriggerAudioReverb_DefineSaveStruct.cpp
// FUNCTION: 0x0079B960
void CCTriggerAudioReverb::DefineSaveStruct(void *templ, void *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template *)templ)->AddField(0x3eec, Gff4::FieldType(0xe));
}

// From src/Audio/0x0079B990_CCTriggerAudioMusicVolume_DefineSaveStruct.cpp
// FUNCTION: 0x0079B990
void __cdecl CCTriggerAudioMusicVolume::DefineSaveStruct(void *templ, void *registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template *)templ)->AddField(0x3ef1, Gff4::FieldType(5));
    ((Gff4::Template *)templ)->AddField(0x3ef2, Gff4::FieldType(5));
    ((Gff4::Template *)templ)->AddField(0x3ef3, Gff4::FieldType(8));
    ((Gff4::Template *)templ)->AddField(0x3ef4, Gff4::FieldType(8));
}

// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(void *templ, void *registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    ((Gff4::Template *)templ)->AddField(0x3eef, Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}
