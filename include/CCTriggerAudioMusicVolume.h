#pragma once
// CCTriggerAudioMusicVolume : CCTrigger, 0x530 bytes (CCTrigger::Create: push
// 0x530, then the constructor 0x0079B440).
#include "CCTrigger.h"
namespace Gff4 { class Template; }

class CCTriggerAudioMusicVolume : public CCTrigger
{
  public:
    CCTriggerAudioMusicVolume(); // 0x0079B440
    virtual ~CCTriggerAudioMusicVolume()
    {
    }
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x00799FA0
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x00799AD0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079AAA0
    virtual int Load(CResGFF *gff, unsigned int *gffStruct,
                     Gff4::BlockRef *mode);  // slot 112, 0x0079A480 (jmp CCTrigger::Load)
    virtual int GetDataClass();  // slot 114, 0x0079B4A0
    virtual int GetTriggerKind() // slot 115: returns 5 (folded with the other constant-returning stubs)
    {
        return 5;
    }
    virtual CCTriggerAudioMusicVolume *AsTriggerAudioMusicVolume() // slot: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void OnEnter(bool controlled); // slot 121, 0x00799380
    virtual void OnExit(bool controlled);  // slot 122, 0x00799A80
    void SetEnterState(int enterState);    // 0x00799350
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079B990
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BC80
    static int s_dataClass;                                 // 0x00C389B0

    int enterState;                         // +0x510
    int exitState;                          // +0x514
    float enterStateDelaySeconds;           // +0x518
    float exitStateDelaySeconds;            // +0x51C
    unsigned char controlledCreatureInside; // +0x520
    unsigned char pad521[3];
    int pad524[3];
};

typedef char CCTriggerAudioMusicVolume_size_0x530[sizeof(CCTriggerAudioMusicVolume) == 0x530 ? 1 : -1];
