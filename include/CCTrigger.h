#pragma once
class ResRef;
// CCTrigger: the area trigger, 0x510 bytes (CCTrigger::Create 0x0067A690: push
// 0x510 before operator new), on CCObject. RTTI CCTrigger (typeinfo
// 0x00C0F520), vftable 0x00B1FEF4 (123 slots: CCObject's 112, then CCTrigger's
// 112..122). Fields from the constructor 0x0079B0B0 and the address library's
// structs rows.
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "CCObject.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
namespace Gff4 { class RootedFile; }

class CCArea;
class CCTriggerTrap;
class CCTriggerAudioReverb;
class CCTriggerAudioVolume;
class CCTriggerAudioMusicVolume;
class CCTriggerAreaTransition;

class CCTrigger : public CCObject
{
  public:
    CCTrigger();          // 0x0079B0B0
    virtual ~CCTrigger(); // 0x0079ADD0 (deleting: 0x0079B070)
    // CCObject's slots CCTrigger overrides
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x00799E10
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x007993C0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0079A7E0
    virtual void SetLocation(CCArea *area, const Math::Vector4f *position,
                             int flag); // slot 62, 0x0079B6B0
    virtual void RemoveFromArea();      // slot 63, 0x0079ACF0
    virtual void RestoreState();        // slot 86, folded Stub::NoOp 0x005BDCF0
    virtual void Update();              // slot 87, 0x00798DB0
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject,
                                       unsigned char runNow); // slot 95, 0x00799850
    virtual int ContainsPoint(const float *point);            // slot 96, 0x00799130
    // CCTrigger's own slots
    virtual int Load(CResGFF *gff, unsigned int *gffStruct,
                     Gff4::BlockRef *mode); // slot 112, 0x0079A1D0
    virtual int LoadTemplate(const ResRef *templateStruct, bool flag,
                             int unused); // slot 113, 0x00799C80
    virtual int GetDataClass();           // slot 114, 0x0079AF20
    virtual CCTrigger *AsTrigger()        // CGameObject slot 10: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual int GetTriggerKind();                                   // slot 115 (folded Stub::Return0..5): INFERRED name
    virtual CCTriggerTrap *AsTriggerTrap();                         // slot 116 (Stub::ReturnThis in the trap): INFERRED
    virtual CCTriggerAudioReverb *AsTriggerAudioReverb();           // slot 117 (reverb and volume): INFERRED
    virtual CCTriggerAudioVolume *AsTriggerAudioVolume();           // slot 118: INFERRED
    virtual CCTriggerAudioMusicVolume *AsTriggerAudioMusicVolume(); // slot 119: INFERRED
    virtual CCTriggerAreaTransition *AsTriggerAreaTransition();     // slot 120: INFERRED
    virtual void OnEnter(bool controlled);                          // slot 121 (Stub::NoOp_4 in the base)
    virtual void OnExit(bool controlled);                           // slot 122 (Stub::NoOp_4 in the base)

    int GetNearestPointOnOutline(const Math::Vector4f *point, Math::Vector4f *out); // 0x00798DE0
    void GetBoundingBox(float *minX, float *minY, float *maxX,
                        float *maxY);      // 0x00799010
    static CCTrigger *__cdecl Create(int type); // 0x0067A690
    static void __cdecl DefineSaveStruct(Gff4::Template *templ,
                                         Gff4::RootedFile *registry);   // 0x0079B840
    static void __cdecl RegisterSaveStruct(Gff4::RootedFile *registry); // 0x0079BA40
    static int s_saveTemplate;                              // 0x00C3899C

    ECBase::ECString linkedTo;   // +0x440
    unsigned char linkedToFlags; // +0x45C
    unsigned char pad45D[3];
    ECBase::ECString keyName; // +0x460
    int autoRemoveKey;        // +0x47C
    int trapOneShot;          // +0x480
    unsigned char cursor;     // +0x484
    unsigned char pad485[3];
    float highlightHeight;        // +0x488
    int pointCount;               // +0x48C
    Vector3f *points;             // +0x490 (LoadFromStruct 0x0079A7E0: new[] with Vector3f's
                                  // constructor 0x00451950)
    int outlineCount;             // +0x494
    unsigned int *outlineIndices; // +0x498
    int pad49C;                   // +0x49C
    int creatorId;                // +0x4A0
    int unk4A4;
    int unk4A8;
    unsigned short reserved4AC;
    unsigned short pad4AE;
    ECBase::ECDynArray<unsigned int> trackedIds4B0; // +0x4B0 (~CCTrigger destroys it through 0x0046C760, ECDynArray's
                                                    // folded destructor)
    float minX, maxX, minY, maxY;                   // +0x4C0
    int reserved4D0;
    int pad4D4[3];
    // Exe quirk: GetNearestPointOnOutline (0x00798DE0) compares the query point against cachedQueryX/Y/Z
    // without ever updating them (only cachedNearestX/Y/Z at +0x4F0 is written).
    float cachedQueryX, cachedQueryY, cachedQueryZ; // +0x4E0
    int unk4EC;
    float cachedNearestX, cachedNearestY, cachedNearestZ; // +0x4F0
    int unk4FC;
    int spawnHandled; // +0x500
    int pad504[3];
};

typedef char CCTrigger_linkedTo_at_0x440[offsetof(CCTrigger, linkedTo) == 0x440 ? 1 : -1];
typedef char CCTrigger_keyName_at_0x460[offsetof(CCTrigger, keyName) == 0x460 ? 1 : -1];
typedef char CCTrigger_trackedIds4B0_at_0x4B0[offsetof(CCTrigger, trackedIds4B0) == 0x4B0 ? 1 : -1];
typedef char CCTrigger_minX_at_0x4C0[offsetof(CCTrigger, minX) == 0x4C0 ? 1 : -1];
typedef char CCTrigger_spawnHandled_at_0x500[offsetof(CCTrigger, spawnHandled) == 0x500 ? 1 : -1];
typedef char CCTrigger_size_0x510[sizeof(CCTrigger) == 0x510 ? 1 : -1];
