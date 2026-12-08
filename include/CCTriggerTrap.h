#pragma once
// CCTriggerTrap : CCTrigger, 0x530 bytes (CCTrigger::Create: push 0x530, then
// the constructor 0x0079B230).
#include "CCTrigger.h"
namespace Gff4 { class Template; }

class CCTriggerTrap : public CCTrigger
{
  public:
    CCTriggerTrap();                            // 0x0079B230
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x00799EE0
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x007998C0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079A9B0 (folded
                                                  // with the area transition's)
    virtual int GetDataClass();                   // slot 114, 0x0079B290
    virtual int GetTriggerKind() // slot 115: returns 2 (folded with the other constant-returning stubs)
    {
        return 2;
    }
    virtual CCTriggerTrap *AsTriggerTrap() // slot: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079B8B0
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BAD0
    static int s_saveTemplate;                              // 0x00C389A0

    int trapDetectable; // +0x510
    int trapDisarmable; // +0x514
    int trapDetection;  // +0x518
    int trapDisarm;     // +0x51C
    int trapOwnerId;    // +0x520
    int pad524[3];
};

typedef char CCTriggerTrap_size_0x530[sizeof(CCTriggerTrap) == 0x530 ? 1 : -1];
