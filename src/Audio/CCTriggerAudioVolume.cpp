#include "Gff4/BlockRef.h"
#include "CCTriggerAudioVolume.h"
#include "CCSoundObject.h"
#include "CClientExoApp.h"
#include <string>
#include <vector>
#include "CCObject.h"
#include "AIMaster.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"

extern unsigned int DAT_00c34aa0;

// From src/Audio/0x00799B90_CCTriggerAudioVolume_WriteSoundListToSave.cpp
// FUNCTION: 0x00799B90
void CCTriggerAudioVolume::WriteSoundListToSave(void* blockRef)
{
    Gff4::BlockRef list;
    int elem[3];
    unsigned int index;

    ((Gff4::BlockRef*)blockRef)->GetStructListField(&list, 0x3eef);
    if (list.block != 0) {
        list.ResizeList(sounds.Size());
        index = 0;
        if (sounds.Size() > 0) {
            do {
                list.GetStructListElement(elem, index);
                unsigned int* p;
                if (index >= sounds.Size()) {
                    p = &DAT_00c34aa0;
                } else {
                    p = sounds.Data() + index;
                }
                CCSoundObject* obj = g_clientExoApp->GetSoundObjectById(*p);
                if (obj != 0) {
                    obj->SaveToStruct(elem);
                }
                index = index + 1;
            } while (index < sounds.Size());
        }
    }
}

// From src/Audio/0x0079A5D0_CCTriggerAudioVolume_ReadFields.cpp
// FUNCTION: 0x0079A5D0
int CCTriggerAudioVolume::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int mode)
{
    int r = CCTriggerAudioReverb::ReadFields(gff, gffStruct, mode);
    ReadSoundList(gff, gffStruct);
    return r;
}

// From src/Audio/0x0079A600_CCTriggerAudioVolume_SaveToStruct.cpp
// FUNCTION: 0x0079A600
void CCTriggerAudioVolume::SaveToStruct(void* blockRef)
{
    CCTriggerAudioReverb::SaveToStruct(blockRef);
    WriteSoundListToSave(blockRef);
}

// From src/Audio/0x0079AB40_CCTriggerAudioVolume_LoadFromStruct.cpp
// FUNCTION: 0x0079AB40
int CCTriggerAudioVolume::LoadFromStruct(void* saveStruct)
{
    if (*(void**)saveStruct != 0) {
        CCTriggerAudioReverb::LoadFromStruct(saveStruct);
        LoadSoundListFromSave(saveStruct);
        return 1;
    }
    return 0;
}

// From src/Audio/0x0079B550_CCTriggerAudioVolume_CCTriggerAudioVolume.cpp
// FUNCTION: 0x0079B550
CCTriggerAudioVolume::CCTriggerAudioVolume()
    : unk530(0.0f)
    , sounds(0)
{
    unk534 = 4.0f;
}

// From src/Audio/0x0079B5F0_CCTriggerAudioVolume_GetDataClass.cpp
// FUNCTION: 0x0079B5F0
int CCTriggerAudioVolume::GetDataClass()
{
    return s_dataClass;
}

// From src/Audio/0x0079BA00_CCTriggerAudioVolume_DefineSaveStruct.cpp
// FUNCTION: 0x0079BA00
void __cdecl CCTriggerAudioVolume::DefineSaveStruct(void* templ, void* registry)
{
    CCTriggerAudioReverb::DefineSaveStruct(templ, registry);
    ((Gff4::Template*)templ)->AddField(0x3eef, Gff4::FieldType(CCSoundObject::SaveTemplate(registry) | 0xc0000000));
}

// From src/Audio/0x0079BD10_CCTriggerAudioVolume_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BD10
void __cdecl CCTriggerAudioVolume::RegisterSaveStruct(void* registry)
{
    Gff4::Template buf(0x56415254);
    CCTriggerAudioVolume::DefineSaveStruct(&buf, registry);
    CCTriggerAudioVolume::s_dataClass = ((Gff4::RootedFile*)registry)->AddTemplate(&buf);
}
