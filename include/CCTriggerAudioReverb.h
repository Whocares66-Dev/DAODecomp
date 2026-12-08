#pragma once
// CCTriggerAudioReverb : CCTrigger, 0x530 bytes (CCTrigger::Create: push 0x530,
// then the constructor 0x0079B340). CCTriggerAudioVolume derives from it (its
// constructor 0x0079B550 calls this one).
#include "CCTrigger.h"
namespace Gff4 { class Template; }

class CCTriggerAudioReverb : public CCTrigger
{
  public:
    CCTriggerAudioReverb();                     // 0x0079B340
    virtual ~CCTriggerAudioReverb();            // 0x0079AF50
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x0079A450
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x007999B0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079A9D0
    virtual int GetDataClass();                   // slot 114, 0x0079B010
    virtual int GetTriggerKind() // slot 115: returns 3 (folded with the other constant-returning stubs)
    {
        return 3;
    }
    virtual CCTriggerAudioReverb *AsTriggerAudioReverb() // slot: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void OnEnter(bool controlled); // slot 121, 0x0079B3D0
    virtual void OnExit(bool controlled);  // slot 122, 0x0079AB70
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079B960
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BBF0
    static int s_dataClass;                                 // 0x00C389A8

    ECBase::ECString reverbString; // +0x510 (ReadFields 0x007999B0 assigns the
                                   // GFF ReverbPreset)
    int priority;                  // +0x52C
};

typedef char CCTriggerAudioReverb_priority_at_0x52C[offsetof(CCTriggerAudioReverb, priority) == 0x52C ? 1 : -1];
typedef char CCTriggerAudioReverb_size_0x530[sizeof(CCTriggerAudioReverb) == 0x530 ? 1 : -1];
