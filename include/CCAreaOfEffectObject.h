#pragma once
#include "CCObject.h"
#include <stddef.h>
class CResGFF;

class StateAnimator;
class CCAreaOfEffectObject : public CCObject
{
  public:
    virtual ~CCAreaOfEffectObject();                      // 0x007E5770 (deleting destructor in slot 0
                                                          // at 0x007E5930)
    virtual CCAreaOfEffectObject *AsAreaOfEffectObject(); // slot 3 (CGameObject), 0x0079AF30 (returns this)
    virtual void SaveToStruct(Gff4::BlockRef *saveStruct);          // override slot 21, matched, 0x007E4C70
    virtual void OnPositionChanged(const Math::Vector4f *position,
                                   int flag); // override slot 31, matched, 0x007E64A0
    virtual void EventHandler(int event, int a, void *data, int b,
                              int c); // override slot 50, matched, 0x007E4A50
    virtual void SetLocation(CCArea *area, const Math::Vector4f *position,
                             int flag); // slot 62, 0x007E60D0
    virtual void RemoveFromArea();      // override slot 63, matched, 0x007E5670
    virtual void RestoreState();        // override slot 86, matched, 0x007E6410
    virtual void Update();              // override slot 87, matched, 0x007E4AF0
    virtual void AIUpdate(float arg);   // override slot 88, matched, 0x007E4780
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int creatorId, int targetId, int abilityId,
                                       unsigned char runNow); // override slot 95, matched, 0x007E4A30
    virtual int ContainsPoint(const float *point);            // override slot 96, matched, 0x007E4810
    // matched methods not in the vtable listing above (exact signatures)
    void AttachToObject(unsigned int ownerId);                                                     // 0x007E64D0
    CCAreaOfEffectObject(unsigned int id);                                                         // 0x007E5F10
    static void CornerFromLocal(const Math::Vector4f *base, const Quaternion *q, float x, float y,
                                Vector3f *out);                                                    // 0x007E4730
    void ExitListedCreatures(int unused);                                                          // 0x007E5560
    void FreeStateBuffers();                                                                       // 0x007E45E0
    void GetCreaturesInside(ECBase::ECDynArray<unsigned int> *outIds);                                                       // 0x007E5E60
    int ReadFields(CResGFF *gff3Struct, unsigned int *resGff,
                   Gff4::BlockRef *gff4Struct); // 0x007E5060
    void ReattachToOwner(CCArea *area,
                         const Math::Vector4f *position); // 0x007E5D80
    void ScanCreatures(const Math::Vector4f *from,
                       const Math::Vector4f *to); // 0x007E5950
    void SetAreaEffectId(int areaEffectId);       // 0x007E4DA0
    void SetCreatorId(unsigned int creatorId);    // 0x007E4720
    void SetShape(char shape, float a, float b);  // 0x007E4920
    int SetStateAnimation(unsigned short state,
                          unsigned char index); // 0x007E4680
    // data members at their proven offsets; bases occupy +0..+0x440 (CCObject
    // sizeof, structs.csv)
    void *stateBuffer0;       // +0x440
    void *stateBuffer1;       // +0x444
    unsigned int *stateFlags; // +0x448
    int unk44C[6];            // +0x44C: two groups of three dwords initialized together
    int stateCount;           // +0x464
    float radius;             // +0x468
    float width;              // +0x46C
    float length;             // +0x470
    int unk474;
    int unk478;
    int unk47C;
    unsigned char unk480[3];
    char shape;                   // +0x483
    void *stateBuffer2;           // +0x484
    Graphics::ISceneInstance *scene; // +0x488 (SetLocation copies CCArea::scene)
    unsigned short *stateAnimIds; // +0x48C
    StateAnimator *stateAnimator; // +0x490
    int stateAnimatorReady;       // +0x494
    int unk498;
    int effectId; // +0x49C
    int unk4A0;
    int stationary; // +0x4A4
    int unk4A8;
    unsigned int creatorId;     // +0x4AC
    unsigned int lastEntered;   // +0x4B0
    unsigned int lastLeft;      // +0x4B4
    int durationMs;             // +0x4B8
    unsigned char durationType; // +0x4BC
    unsigned char unk4BD[0x3];
    int spellLevel;          // +0x4C0
    int placeAtOwnerPending; // +0x4C4
    Vector3f *corners;       // +0x4C8 (new Vector3f[4] in SetShape)
    int areaEffectId;        // +0x4CC
    int unk4D0;
    int abilityId;         // +0x4D4
    bool heartbeatPending; // +0x4D8
    unsigned char unk4D9[0x3];
    int flags;                                // +0x4DC
    ECBase::ECDynArray<int> stampedGridCells; // +0x4E0
    // static_assert(sizeof(CCAreaOfEffectObject) == 0x4F0);  // structs.csv
};
