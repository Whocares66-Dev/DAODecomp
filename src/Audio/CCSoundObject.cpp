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
#include "CCModule.h"

namespace std {
template <> basic_string<wchar_t>::~basic_string();
}


extern unsigned char DAT_00B59404;

void RemoveFromArea();

__forceinline void AddFieldInline(Gff4::Template& local, unsigned int id, unsigned int value)
{
    Gff4::FieldType typeWord(value);
    local.AddField(id, typeWord);
}

// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = 1;
    playingAsked = 0;
    occludable = 1;
    field_0x4a4 = 0;
    inWorld = 0;
    SetVisible(true);
}

// FUNCTION: 0x007C1FF0
void CCSoundObject::Stop()
{
    if (eventInstance != 0) {
        playingAsked = 0;
        eventInstance->Stop(0);
    }
}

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

// FUNCTION: 0x007C2BE0
int CCSoundObject::LoadFromSaveStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = static_cast<Gff4::BlockRef*>(saveStruct);
    int ok = CCObject::LoadFromStruct(blk);

    ok |= 1;
    saveStruct = 0;
    tagText = blk->GetStringById(0x4204, &saveStruct);
    saveStruct = 0;
    active = blk->GetRawDword(0x4205, reinterpret_cast<unsigned int*>(&saveStruct)) != 0;
    saveStruct = 0;
    sound = blk->GetStringById(0x4206, &saveStruct);
    saveStruct = 0;
    position.x = blk->GetFloat(0x4207, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    position.y = blk->GetFloat(0x4208, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    position.z = blk->GetFloat(0x4209, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.x = blk->GetFloat(0x420a, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.y = blk->GetFloat(0x420b, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.z = blk->GetFloat(0x420c, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    orientation.w = blk->GetFloat(0x420d, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    volume = blk->GetFloat(0x420e, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    pitch = blk->GetFloat(0x420f, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    fadeInMs = blk->GetRawDword(0x4210, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    fadeOutMs = blk->GetRawDword(0x4211, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    maxDistanceMult = blk->GetFloat(0x4212, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneInside = blk->GetFloat(0x4213, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneOutside = blk->GetFloat(0x4214, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    coneVolume = blk->GetFloat(0x4215, *reinterpret_cast<const float*>(&saveStruct));
    saveStruct = 0;
    priority = blk->GetRawDword(0x4216, reinterpret_cast<unsigned int*>(&saveStruct));
    saveStruct = 0;
    occludable = blk->GetRawDword(0x4217, reinterpret_cast<unsigned int*>(&saveStruct)) != 0;
    int g = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, g);
    return ok;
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
