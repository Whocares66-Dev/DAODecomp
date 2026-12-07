#pragma once
#include "CCObject.h"
#include "LocString.h"
#include <stddef.h>

class CCWayPoint : public CCObject
{
  public:
    virtual ~CCWayPoint(); // 0x007C4420 (body); deleting destructor at 0x007C4950
    virtual CCWayPoint *AsWayPoint();
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock);      // 0x007C3C30
    virtual void RequestAILevelUpdate(bool current); // 0x007C4910 (CCObject's slot 41)
    virtual int GetHealth();
    virtual void RestoreState(); /* override slot 86, not yet matched, named after
                                    CCAreaOfEffectObject::RestoreState */
    virtual void Update();
    // matched methods not in the vtable listing above (exact signatures)
    CCWayPoint(unsigned int objectId);          // 0x007C3A30
    void ForScript_SetMapPinState(int enabled); // 0x007C4930
    int Load(CResGFF *gff3, unsigned int *structId,
             Gff4::BlockRef *saveStruct);      // 0x007C4520
    void SetMapNoteLocString(LocString arg);   // 0x007C39C0
    void SetMapNoteText(ECBase::ECString arg); // 0x007C3950
    void UpdateMapNoteList();                  // 0x007C4370
    // data members at their proven offsets; bases occupy +0..+0x440 (CCObject
    // sizeof, structs.csv)
    int hasMapNote;                              // +0x440
    int mapNoteEnabled;                          // +0x444
    int mapNoteType;                             // +0x448
    SmartData::Attribute<TlkString> mapNote;     // +0x44C
    SmartData::Attribute<ECBase::ECString> icon; // +0x480
    unsigned char unk4A8[8];
};

typedef char CCWayPoint_hasMapNote_at_0x440[offsetof(CCWayPoint, hasMapNote) == 0x440 ? 1 : -1];
typedef char CCWayPoint_mapNote_at_0x44C[offsetof(CCWayPoint, mapNote) == 0x44C ? 1 : -1];
typedef char CCWayPoint_icon_at_0x480[offsetof(CCWayPoint, icon) == 0x480 ? 1 : -1];
typedef char CCWayPoint_size_0x4B0[sizeof(CCWayPoint) == 0x4B0 ? 1 : -1];

// Free functions defined in CCWayPoint.cpp, declared here once for all users.
namespace SaveSchema
{
void * MakeWPT1Template(void *);
} // namespace SaveSchema
