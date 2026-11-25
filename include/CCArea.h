#pragma once
#include "Math/Vector4f.h"
// CCArea: a loaded area (level). The one definition of the class.
//
// From the exe: RTTI bases and offsets CGameObject +0x0, CResARE +0x18, SEffectsHolder +0xCC, SmartData::SmartObject
// +0xD4 (the constructor 0x00688CB0 and copy constructor 0x0068C1E0 set the seven vftables: CCArea::vftable 0x00B0DE04
// and _at_18/_at_cc/_at_d4/_at_dc/_at_f0/_at_f4); sizeof 0x6E8 (data/structs.csv). The bases' sizes from their headers
// put the first member of CCArea's own at +0x12C, as the exe has it.
//
// Virtual functions: the overrides the exe's tables show.
// - Primary table (CGameObject's 29 slots, no new ones): slot 0 destructor, 15 AsEffectsHolder, 24 GetDebugString.
//   Slot 2 (0x0079AF30, folded "return this") overrides CGameObject's vf08 and is not declared: EffectsHolder's slot 2
//   is also named vf08 with another return type, so one declaration here would override both.
// - SEffectsHolder table (+0xCC): Get 8, GetObjectType 9, RunEventScript 10, GetObjectTimer 11, CreateVisualForEffect 15,
//   CreateVisual 16, RemoveVfx 17 (and slot 2, 0x00689A90 returning effectList: EffectsHolder::vf08, see above).
// - SmartObject table (+0xD4): GetClassInfo 0, Clone 1, RegisterClass 2, RegisterMessageHandlers 3, destructor 4, and
//   slot 5, CCArea::CloneArea 0x0068CA40. SmartData/SmartObject.h does not declare a sixth slot of its own table yet,
//   so CloneArea is not declared here (declared, it would become a new slot 29 of the primary table instead).
//
// Data members: the ones matched code proves and uses, at their offsets; the bytes between stay padding until a
// function proves them (dev: tools/classview.py CCArea lists every member seen so far).
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "CResARE.h"
#include "SEffectsHolder.h"
#include "ECBase/ECDynArray.h"

class IKDNode;
class CCObject;
class MovementPath;

class OnMinimapScaleChangedMessage;
class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject {
public:
    // The exe's overloaded name for the message handlers (the template arguments of the handler RTTI carry it);
    // the bodies are the HandleMessage_<Message> functions below.
    bool HandleMessage(const OnMinimapScaleChangedMessage& message);
    // primary table (CGameObject)
    virtual ~CCArea();                                                    // 0x0068A7E0 (deleting: 0x0068BF70)
    virtual void* AsEffectsHolder();                                      // 0x006898F0
    virtual void GetDebugString(void* outString);                         // 0x0067AED0
    // SEffectsHolder table
    virtual unsigned int Get();                                           // 0x00689A80
    virtual unsigned char GetObjectType();                                // 0x006898D0
    virtual void RunEventScript(int event_id);                            // 0x00689B20
    virtual void* GetObjectTimer();                                       // 0x006898E0
    virtual int CreateVisualForEffect(void* effect);                      // 0x0067AB40
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);     // 0x0067C070
    virtual void RemoveVfx(int handle, int immediate);                    // 0x00695360
    // SmartObject table
    virtual Messages::ClassInfo* GetClassInfo();                          // 0x006898C0
    virtual void* Clone();                                                // 0x0068CAC0
    virtual int RegisterClass();                                          // 0x00689BF0
    virtual void RegisterMessageHandlers();                               // 0x0067F9E0

    void RemoveFromCreatureTree(void* creature);                          // 0x0067D0F0
    void RestoreStateOnObjects();                                         // 0x0067C0D0
    void GetReverbPresetAtPoint(float* point, ECBase::ECString* outName);  // reverb preset name at a point (0x006AA4D0 calls it)
    // CCCreature::SnapToGround 0x006B1790: a free spot near pos along dir / a safe location around position
    int NearestFree(const Math::Vector4f* pos, const Math::Vector4f* dir, float radius, MovementPath* path, int reachable, Math::Vector4f* out);
    int GetSafeLocation(const Math::Vector4f* position, float maxRadius, MovementPath* path, int reachable, Math::Vector4f* out, bool snap, int creatureCheck, float minRadius);
    void RemoveObject(unsigned int objectId);                             // 0x0068B050

    char pad12C[0x584 - 0x12C];
    IKDNode* creatureTree;                                                // +0x584 the creature k-d tree's root
    char pad588[0x690 - 0x588];
    ECBase::ECDynArray<unsigned int> objectIds;                           // +0x690 every object in the area
    char pad6A0[0x6E8 - 0x6A0];
};
