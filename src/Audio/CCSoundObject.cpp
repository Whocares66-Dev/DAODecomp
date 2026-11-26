#include "SoundEventInstance.h"
#include "CCSoundObject.h"
#include "SoundManager.h"
#include "CCArea.h"
#include "Gff4/BlockRef.h"
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "dao_vc8_intrin.h"
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "ECBase/ECString.h"
#include "CResGFF.h"

namespace std
{
template <> basic_string<wchar_t>::~basic_string();
}
// Other matched SmartObject constructors inherit these two concrete methods.
// Turn the incorrect pure specifiers into static constants without changing layout.
// These headers carry different declarations for their dependencies.
// Isolate the alternate views while keeping the base classes used below.
extern unsigned char DAT_00B59404;
void RemoveFromArea();

// Complete the verified vector specialization's cleanup declarations.
__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value)
{
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}

// From src/Audio/0x007C2010_CCSoundObject_OnPositionChanged.cpp

// FUNCTION: 0x007C2010
void CCSoundObject::OnPositionChanged(void* position, int flag)
{
    CCObject::OnPositionChanged(position, flag);
    if (eventInstance != 0) {
        eventInstance->Set3DPosition(&this->position);
    }
}

// From src/Audio/0x007C2040_CCSoundObject_OnOrientationChanged.cpp
// FUNCTION: 0x007C2040
void CCSoundObject::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    if (eventInstance != 0) {
        eventInstance->Set3DOrientation(&orientation);
    }
}

// From src/Audio/0x007C2060_CCSoundObject_SetAddToAreaFlag.cpp
// FUNCTION: 0x007C2060
void CCSoundObject::SetAddToAreaFlag(bool flag)
{
    field_0x4a4 = flag;
}

// From src/Audio/0x007C2090_CCSoundObject_SetActive.cpp
// FUNCTION: 0x007C2090
void CCSoundObject::SetActive(unsigned char inWorld)
{
    this->inWorld = inWorld;
    if (!inWorld) {
        Stop();
        SoundEventInstance* inst = eventInstance;
        if (inst != 0) {
            inst->~SoundEventInstance();
            ::operator delete(inst);
            eventInstance = 0;
        }
    } else {
        if (eventInstance == 0) {
            CreateEventInstance();
        }
    }
}

// From src/Audio/0x007C2150_CCSoundObject_AIUpdate.cpp
// FUNCTION: 0x007C2150
void CCSoundObject::AIUpdate(float dt)
{
    if (active != 0 && playingAsked == 0 && inWorld != 0) {
        void* sm = SoundManager::Get();
        if (*(int*)((char*)sm + 0x5c) != 9) {
            Play();
        }
    }
}

// From src/Audio/0x007C2190_CCSoundObject_SetActive.cpp
// FUNCTION: 0x007C2190
void CCSoundObject::SetActive(bool active)
{
    if (active != this->active) {
        this->active = active;
        if (active) {
            Play();
            return;
        }
        Stop();
    }
}

// From src/Audio/0x007C2710_CCSoundObject_RemoveFromArea.cpp
// FUNCTION: 0x007C2710
void CCSoundObject::RemoveFromArea()
{
    CCArea* area = GetArea();
    if (area != 0) {
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
    }
    areaId = -1;
}

// From src/Audio/0x007C2970_CCSoundObject_SaveToStruct.cpp
// FUNCTION: 0x007C2970
void CCSoundObject::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    blk->SetStringById(0x4204, &tagText);
    saveStruct = (void*)(unsigned int)active;
    blk->SetInt32(0x4205, &saveStruct);
    blk->SetStringById(0x4206, &sound);
    blk->SetFloat(0x4207, &position.x);
    blk->SetFloat(0x4208, &position.y);
    blk->SetFloat(0x4209, &position.z);
    blk->SetFloat(0x420a, &orientation.x);
    blk->SetFloat(0x420b, &orientation.y);
    blk->SetFloat(0x420c, &orientation.z);
    *(float*)&saveStruct = 1.0f;
    blk->SetFloat(0x420d, (float*)&saveStruct);
    blk->SetFloat(0x420e, &volume);
    blk->SetFloat(0x420f, &pitch);
    blk->SetInt32(0x4210, &fadeInMs);
    blk->SetInt32(0x4211, &fadeOutMs);
    blk->SetFloat(0x4212, &maxDistanceMult);
    blk->SetFloat(0x4213, &coneInside);
    blk->SetFloat(0x4214, &coneOutside);
    blk->SetFloat(0x4215, &coneVolume);
    blk->SetInt32(0x4216, &priority);
    saveStruct = (void*)(unsigned int)occludable;
    blk->SetInt32(0x4217, &saveStruct);
}

// From src/Audio/0x007C27A0_CCSoundObject_CCSoundObject.cpp
// FUNCTION: 0x007C27A0
CCSoundObject::~CCSoundObject()
{
    RemoveFromArea();
    if (eventInstance != 0) {
        eventInstance->Stop(0);
        SoundEventInstance* p = eventInstance;
        if (p != 0) {
            p->~SoundEventInstance();
            ::operator delete(p);
            eventInstance = 0;
        }
    }
}

// From src/Audio/0x007C3170_CCSoundObject_SaveTemplate.cpp
// FUNCTION: 0x007C3170
unsigned int CCSoundObject::SaveTemplate(void* schema)
{
    Gff4::Template local(0x31444e53);
    CCObject::SaveSchema_IdTagPosition(&local, (int)schema);
    AddFieldInline(local, 0x4204, 0xe);
    AddFieldInline(local, 0x4205, 5);
    AddFieldInline(local, 0x4206, 0xe);
    AddFieldInline(local, 0x4207, 8);
    AddFieldInline(local, 0x4208, 8);
    AddFieldInline(local, 0x4209, 8);
    AddFieldInline(local, 0x420a, 8);
    AddFieldInline(local, 0x420b, 8);
    AddFieldInline(local, 0x420c, 8);
    AddFieldInline(local, 0x420d, 8);
    AddFieldInline(local, 0x420e, 8);
    AddFieldInline(local, 0x420f, 8);
    AddFieldInline(local, 0x4210, 5);
    AddFieldInline(local, 0x4211, 5);
    AddFieldInline(local, 0x4212, 8);
    AddFieldInline(local, 0x4213, 8);
    AddFieldInline(local, 0x4214, 8);
    AddFieldInline(local, 0x4215, 8);
    AddFieldInline(local, 0x4216, 5);
    AddFieldInline(local, 0x4217, 5);
    return ((Gff4::RootedFile*)schema)->AddTemplate(&local);
}

// From src/Audio/0x007C21C0_CCSoundObject_ReadFields.cpp
// FUNCTION: 0x007C21C0
int CCSoundObject::ReadFields(CResGFF* reader, unsigned int* structRef, unsigned int mode)
{
    CCObject::ReadFields(reader, structRef, mode);
    __declspec(align(16)) int unused = mode;
    int success;
    CResGFF* gff = (CResGFF*)reader;
    SetActive(gff->ReadFieldINT(structRef, "Active", &success, active) != 0);
    {
        sound = gff->ReadFieldCExoString(structRef, "Sound", &success, L"");
    }
    volume = gff->ReadFieldFLOAT(structRef, "Volume", &success, 0.0f);
    pitch = gff->ReadFieldFLOAT(structRef, "Pitch", &success, 0.0f);
    fadeInMs = gff->ReadFieldINT(structRef, "FadeIn", &success, 0);
    fadeOutMs = gff->ReadFieldINT(structRef, "FadeOut", &success, 0);
    maxDistanceMult = gff->ReadFieldFLOAT(structRef, "MaxDistanceMult", &success, 0.0f);
    coneInside = gff->ReadFieldFLOAT(structRef, "ConeInside", &success, 0.0f);
    coneOutside = gff->ReadFieldFLOAT(structRef, "ConeOutside", &success, 0.0f);
    coneVolume = gff->ReadFieldFLOAT(structRef, "ConeVolume", &success, 0.0f);
    priority = gff->ReadFieldINT(structRef, "Priority", &success, 0);
    occludable = gff->ReadFieldINT(structRef, "Occludable", &success, 0) != 0;
    return 1;
}
