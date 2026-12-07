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
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject,
                                       unsigned char runNow); // override slot 95, matched, 0x007E4A30
    virtual int ContainsPoint(const float *point);            // override slot 96, matched, 0x007E4810
    // matched methods not in the vtable listing above (exact signatures)
    void AttachToObject(unsigned int ownerId);                                                     // 0x007E64D0
    CCAreaOfEffectObject(unsigned int id);                                                         // 0x007E5F10
    static void CornerFromLocal(const __m128 *base, const Quaternion *q, float x, float y, __m128 *out); // 0x007E4730
    void ExitListedCreatures(int unused);                                                          // 0x007E5560
    void FreeStateBuffers();                                                                       // 0x007E45E0
    void GetCreaturesInside(void *outIds);                                                         // 0x007E5E60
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
    unsigned char shape;          // +0x483
    void *stateBuffer2;           // +0x484
    void *scene;                  // +0x488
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
    unsigned int durationMs;    // +0x4B8
    unsigned char durationType; // +0x4BC
    unsigned char unk4BD[0x3];
    int spellLevel;          // +0x4C0
    int placeAtOwnerPending; // +0x4C4
    Math::Vector4f *corners; // +0x4C8
    int areaEffectId;        // +0x4CC
    int unk4D0;
    int abilityId;         // +0x4D4
    bool heartbeatPending; // +0x4D8
    unsigned char unk4D9[0x3];
    unsigned int flags;                                // +0x4DC
    ECBase::ECDynArray<unsigned int> stampedGridCells; // +0x4E0
    // static_assert(sizeof(CCAreaOfEffectObject) == 0x4F0);  // structs.csv
};

typedef char CCAreaOfEffectObject_stateBuffer0_at_0x440[offsetof(CCAreaOfEffectObject, stateBuffer0) == 0x440 ? 1 : -1];
typedef char CCAreaOfEffectObject_stateBuffer1_at_0x444[offsetof(CCAreaOfEffectObject, stateBuffer1) == 0x444 ? 1 : -1];
typedef char CCAreaOfEffectObject_stateFlags_at_0x448[offsetof(CCAreaOfEffectObject, stateFlags) == 0x448 ? 1 : -1];
typedef char CCAreaOfEffectObject_stateCount_at_0x464[offsetof(CCAreaOfEffectObject, stateCount) == 0x464 ? 1 : -1];
typedef char CCAreaOfEffectObject_radius_at_0x468[offsetof(CCAreaOfEffectObject, radius) == 0x468 ? 1 : -1];
typedef char CCAreaOfEffectObject_width_at_0x46C[offsetof(CCAreaOfEffectObject, width) == 0x46C ? 1 : -1];
typedef char CCAreaOfEffectObject_length_at_0x470[offsetof(CCAreaOfEffectObject, length) == 0x470 ? 1 : -1];
typedef char CCAreaOfEffectObject_shape_at_0x483[offsetof(CCAreaOfEffectObject, shape) == 0x483 ? 1 : -1];
typedef char CCAreaOfEffectObject_stateBuffer2_at_0x484[offsetof(CCAreaOfEffectObject, stateBuffer2) == 0x484 ? 1 : -1];
typedef char CCAreaOfEffectObject_scene_at_0x488[offsetof(CCAreaOfEffectObject, scene) == 0x488 ? 1 : -1];
typedef char CCAreaOfEffectObject_stateAnimIds_at_0x48C[offsetof(CCAreaOfEffectObject, stateAnimIds) == 0x48C ? 1 : -1];
typedef char
    CCAreaOfEffectObject_stateAnimator_at_0x490[offsetof(CCAreaOfEffectObject, stateAnimator) == 0x490 ? 1 : -1];
typedef char
    CCAreaOfEffectObject_stateAnimatorReady_at_0x494[offsetof(CCAreaOfEffectObject, stateAnimatorReady) == 0x494 ? 1
                                                                                                                 : -1];
typedef char CCAreaOfEffectObject_effectId_at_0x49C[offsetof(CCAreaOfEffectObject, effectId) == 0x49C ? 1 : -1];
typedef char CCAreaOfEffectObject_stationary_at_0x4A4[offsetof(CCAreaOfEffectObject, stationary) == 0x4A4 ? 1 : -1];
typedef char CCAreaOfEffectObject_creatorId_at_0x4AC[offsetof(CCAreaOfEffectObject, creatorId) == 0x4AC ? 1 : -1];
typedef char CCAreaOfEffectObject_lastEntered_at_0x4B0[offsetof(CCAreaOfEffectObject, lastEntered) == 0x4B0 ? 1 : -1];
typedef char CCAreaOfEffectObject_lastLeft_at_0x4B4[offsetof(CCAreaOfEffectObject, lastLeft) == 0x4B4 ? 1 : -1];
typedef char CCAreaOfEffectObject_durationMs_at_0x4B8[offsetof(CCAreaOfEffectObject, durationMs) == 0x4B8 ? 1 : -1];
typedef char CCAreaOfEffectObject_durationType_at_0x4BC[offsetof(CCAreaOfEffectObject, durationType) == 0x4BC ? 1 : -1];
typedef char CCAreaOfEffectObject_spellLevel_at_0x4C0[offsetof(CCAreaOfEffectObject, spellLevel) == 0x4C0 ? 1 : -1];
typedef char CCAreaOfEffectObject_placeAtOwnerPending_at_0x4C4
    [offsetof(CCAreaOfEffectObject, placeAtOwnerPending) == 0x4C4 ? 1 : -1];
typedef char CCAreaOfEffectObject_corners_at_0x4C8[offsetof(CCAreaOfEffectObject, corners) == 0x4C8 ? 1 : -1];
typedef char CCAreaOfEffectObject_areaEffectId_at_0x4CC[offsetof(CCAreaOfEffectObject, areaEffectId) == 0x4CC ? 1 : -1];
typedef char CCAreaOfEffectObject_abilityId_at_0x4D4[offsetof(CCAreaOfEffectObject, abilityId) == 0x4D4 ? 1 : -1];
typedef char
    CCAreaOfEffectObject_heartbeatPending_at_0x4D8[offsetof(CCAreaOfEffectObject, heartbeatPending) == 0x4D8 ? 1 : -1];
typedef char CCAreaOfEffectObject_flags_at_0x4DC[offsetof(CCAreaOfEffectObject, flags) == 0x4DC ? 1 : -1];
typedef char
    CCAreaOfEffectObject_stampedGridCells_at_0x4E0[offsetof(CCAreaOfEffectObject, stampedGridCells) == 0x4E0 ? 1 : -1];
typedef char CCAreaOfEffectObject_size_0x4F0[sizeof(CCAreaOfEffectObject) == 0x4F0 ? 1 : -1];

// Free functions defined in CCAreaOfEffectObject.cpp, declared here once for all users.
namespace SaveSchema
{
unsigned int MakeAOE1Template(void *);
} // namespace SaveSchema
