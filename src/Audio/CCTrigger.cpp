#include "CCTriggerAudioMusicVolume.h"
#include "CCSoundObject.h"
#include "CCTriggerAudioVolume.h"
#include "CClientExoApp.h"
#include "Gff4/Template.h"
#include "CCTriggerAudioReverb.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"

extern unsigned int DAT_00c34aa0;
extern unsigned int DAT_00C34AA0[];

class CResGFF {
public:
    ECBase::ECString ReadFieldCExoString(void* structRef, const char* label, int* success, const ECBase::ECString& def);
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};

namespace Gff4 {
}

// From src/Audio/0x0079A480_CCTriggerAudioMusicVolume_Load.cpp
// FUNCTION: 0x0079A480
int CCTriggerAudioMusicVolume::Load(void* gff, void* gffStruct, int mode)
{
    return CCTrigger::Load(gff, gffStruct, mode);
}

// From src/Audio/0x0079AD70_CCTriggerAudioVolume_RemoveFromArea.cpp
// FUNCTION: 0x0079AD70
void CCTriggerAudioVolume::RemoveFromArea()
{
    CCTrigger::RemoveFromArea();
    unsigned int n = sounds.Size();
    for (unsigned int i = 0; i < n; ++i) {
        unsigned int* p;
        if (i >= sounds.Size()) {
            p = &DAT_00c34aa0;
        } else {
            p = &sounds.Data()[i];
        }
        CCSoundObject* obj = g_clientExoApp->GetSoundObjectById(*p);
        obj->RemoveFromArea();
    }
}

// From src/Audio/0x0079B7D0_CCTriggerAudioVolume_SetLocation.cpp
// FUNCTION: 0x0079B7D0
void CCTriggerAudioVolume::SetLocation(CCArea* area, void* position, int flag)
{
    CCTrigger::SetLocation(area, position, flag);
    unsigned int count = sounds.Size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int* p;
            if (i >= sounds.Size())
                p = &DAT_00C34AA0[0];
            else
                p = &sounds.Data()[i];
            CCSoundObject* so = g_clientExoApp->GetSoundObjectById(*p);
            so->AddToArea(area);
            ++i;
        } while (i < count);
    }
}

// From src/Audio/0x0079B960_CCTriggerAudioReverb_DefineSaveStruct.cpp
// FUNCTION: 0x0079B960
void CCTriggerAudioReverb::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eec, Gff4::FieldType(0xe));
}

// From src/Audio/0x0079B990_CCTriggerAudioMusicVolume_DefineSaveStruct.cpp
// FUNCTION: 0x0079B990
void __cdecl CCTriggerAudioMusicVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTrigger::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3ef1, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef2, Gff4::FieldType(5));
    ((Gff4::Template*)templ)->AddField(0x3ef3, Gff4::FieldType(8));
    ((Gff4::Template*)templ)->AddField(0x3ef4, Gff4::FieldType(8));
}

// From src/Audio/0x007999B0_CCTriggerAudioReverb_ReadFields.cpp
// FUNCTION: 0x007999B0
int CCTriggerAudioReverb::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int mode)
{
    int success;
    {
        this->reverbString = ((CResGFF*)gff)->ReadFieldCExoString(gffStruct, "ReverbPreset", &success, L"");
    }
    this->priority = ((CResGFF*)gff)->ReadFieldINT(gffStruct, "Priority", &success, 0);
    return CCTrigger::ReadFields(gff, gffStruct, mode);
}

// From src/Audio/0x00799FA0_CCTriggerAudioMusicVolume_SaveToStruct.cpp
// FUNCTION: 0x00799FA0
void CCTriggerAudioMusicVolume::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef1, &this->unk510);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef2, &this->unk514);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef3, &this->unk518);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef4, &this->unk51C);
}

// From src/Audio/0x0079A450_CCTriggerAudioReverb_SaveToStruct.cpp
// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetStringById(0x3eec, &this->reverbString);
}

// From src/Audio/0x0079A9D0_CCTriggerAudioReverb_LoadFromStruct.cpp
// FUNCTION: 0x0079A9D0
int CCTriggerAudioReverb::LoadFromStruct(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        CCTrigger::LoadFromStruct(blockRef);
        this->reverbString = ((Gff4::BlockRef*)blockRef)->GetStringById(0x3eec, L"");
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079AAA0_CCTriggerAudioMusicVolume_LoadFromStruct.cpp
// FUNCTION: 0x0079AAA0
int CCTriggerAudioMusicVolume::LoadFromStruct(void* blockRef)
{
    Gff4::BlockRef* br = (Gff4::BlockRef*)blockRef;
    if (*(int*)blockRef != 0) {
        CCTrigger::LoadFromStruct(blockRef);
        blockRef = 0;
        unk510 = br->GetRawDword(0x3ef1, (unsigned*)&blockRef);
        blockRef = 0;
        unk514 = br->GetRawDword(0x3ef2, (unsigned*)&blockRef);
        *(float*)&blockRef = 0.0f;
        unk518 = br->GetFloat(0x3ef3, *((float*)&blockRef));
        *(float*)&blockRef = 0.0f;
        unk51C = br->GetFloat(0x3ef4, *((float*)&blockRef));
        return 1;
    }
    return 0;
}
