// The original translation unit of the object 0x0079B840..0x0079BA40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CResGFF.h"
#include "CCTriggerTrap.h"
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "Gff4/Template.h"
#include <windows.h>
#include "Gff4/RootedFile.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "Gff4/BlockRef.h"

int CCTriggerTrap::s_saveTemplate;

#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>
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

#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"

// From src/World/0x0079B230_CCTriggerTrap_CCTriggerTrap.cpp
// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    trapOwnerId = -1;
}

// From src/World/0x0079B290_CCTriggerTrap_GetDataClass.cpp
// FUNCTION: 0x0079B290
int CCTriggerTrap::GetDataClass()
{
    return s_saveTemplate;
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

// From src/World/0x0079BAD0_CCTriggerTrap_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BAD0
void CCTriggerTrap::RegisterSaveStruct(void *registry)
{
    Gff4::Template t(0x50545254);
    DefineSaveStruct(&t, registry);
    s_saveTemplate = ((Gff4::RootedFile *)registry)->AddTemplate(&t);
}

// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void *registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&buf);
}
