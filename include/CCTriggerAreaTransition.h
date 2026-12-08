#pragma once
// CCTriggerAreaTransition : CCTrigger, 0x520 bytes (CCTrigger::Create: push
// 0x520, then the constructor 0x0079B2C0).
#include "CCTrigger.h"
namespace Gff4 { class RootedFile; }
namespace Gff4 { class Template; }

class CCTriggerAreaTransition : public CCTrigger
{
  public:
    CCTriggerAreaTransition(); // 0x0079B2C0
    // The destructor is the implicit one
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x00799F70
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x00799970
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079A9B0 (folded with the trap's)
    virtual int GetDataClass();                   // slot 114, 0x0079B300
    virtual int GetTriggerKind() // slot 115: returns 1 (folded with the other constant-returning stubs)
    {
        return 1;
    }
    virtual CCTriggerAreaTransition *AsTriggerAreaTransition() // slot: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079B930
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BB60
    static int s_saveTemplate;                              // 0x00C389A4

    unsigned short loadScreenId; // +0x510
    unsigned short pad512;
    int pad514[3];
};

typedef char CCTriggerAreaTransition_size_0x520[sizeof(CCTriggerAreaTransition) == 0x520 ? 1 : -1];
