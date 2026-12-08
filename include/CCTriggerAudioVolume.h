#pragma once
// CCTriggerAudioVolume : CCTriggerAudioReverb, 0x540 bytes (CCTrigger::Create:
// push 0x540, then the constructor 0x0079B550, which calls
// CCTriggerAudioReverb's 0x0079B340 and FixedArray<unsigned int>'s 0x00455B30).
#include "CCTriggerAudioReverb.h"
#include "FixedArray.h"
namespace Gff4 { class Template; }

class CCTriggerAudioVolume : public CCTriggerAudioReverb
{
  public:
    CCTriggerAudioVolume(); // 0x0079B550
    virtual ~CCTriggerAudioVolume()
    {
    }
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x0079A600
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x0079A5D0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079AB40
    virtual void SetLocation(CCArea *area, const Math::Vector4f *position,
                             int flag); // slot 62, 0x0079B7D0
    virtual void RemoveFromArea();      // slot 63, 0x0079AD70
    virtual int Load(CResGFF *gff, unsigned int *gffStruct,
                     Gff4::BlockRef *mode);   // slot 112, 0x0079A490
    virtual int GetDataClass();   // slot 114, 0x0079B5F0
    virtual int GetTriggerKind(); // slot 115: returns 4 (the fold of the constant-four getters, 0x00A11120)
    virtual CCTriggerAudioVolume *AsTriggerAudioVolume() // slot 118: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    void WriteSoundListToSave(Gff4::BlockRef *blockRef);                // 0x00799B90
    int ReadSoundList(CResGFF *gff, unsigned int *gffStruct); // 0x0079A000
    int LoadSoundListFromSave(Gff4::BlockRef *blockRef);                // 0x0079A620
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079BA00
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BD10
    static int s_dataClass;                                 // 0x00C389AC

    float boundingRadius;            // +0x530
    float unk534;                    // +0x534
    FixedArray<unsigned int> sounds; // +0x538: the sound object ids (ReadSoundList)
};

typedef char CCTriggerAudioVolume_sounds_at_0x538[offsetof(CCTriggerAudioVolume, sounds) == 0x538 ? 1 : -1];
typedef char CCTriggerAudioVolume_size_0x540[sizeof(CCTriggerAudioVolume) == 0x540 ? 1 : -1];
