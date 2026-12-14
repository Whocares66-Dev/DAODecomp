#pragma once
#include "NoWinClassMacros.h"
// CCPlaceable: RTTI bases CCObject (+0) and ItemPossessor (+0x440, its own
// 9-slot vftable 0x00B1BF30); sizeof 0x6F0 (structs.csv: operator new(0x6F0) at
// 0x00683475, constructor 0x00750CE0). The vftable 0x00B1C084 has 116 slots:
// CCObject's 112 and four of its own (112..115). Own fields at their
// structs.csv offsets, each with the instruction that proves it there; the
// bytes between are padding until a function shows them.
#include "CCObject.h"
#include "ItemPossessor.h"
#include "TlkString.h"
#include "CResRef.h"
#include "ResRef.h"
#include "Resources.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "FixedArray.h"
#include "ItemRepository.h"
#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros: they would rename the
                    // GetClassInfo/RegisterClass overrides (to ...A) and add
                    // two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif

class CResGFF;
class CCCreature;
class CRoom;
class CCommand;
class DisplayFloatyMessage;
class AcquireItemMessage;
class PlaceableStateTable;
namespace Gff4
{
class Template;
class BlockRef;
class RootedFile;
} // namespace Gff4
namespace Math
{
class Vector4f;
}
namespace Pathfinding
{
class AreaGridEntry;
}

class InventoryClosedMessage;
class CCPlaceable : public CCObject, public ItemPossessor
{
  public:
    CCPlaceable(int id);                    // 0x00750CE0
    CCPlaceable(const CCPlaceable &source); // 0x00752110
    virtual ~CCPlaceable();                 // 0x00751160 (scalar deleting 0x007515B0)

    // overrides of CCObject's slots (CCPlaceable's table 0x00B1C084)
    virtual void SaveToStruct(Gff4::BlockRef *saveStruct); // slot 21, 0x0074D600
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags); // slot 23, 0x00750370
    virtual Math::Vector4f *GetStrikePoint(Math::Vector4f *out,
                                           const Math::Vector4f *from); // slot 29, 0x0074D580
    virtual void SetFacingAngle(float angle);                           // slot 30, 0x0074BB10
    virtual void OnPositionChanged(const Math::Vector4f *position,
                                   int flag); // slot 31, 0x0074BB70
    virtual bool InMeleeReach(CCCreature *other,
                              Math::Vector4f *position);    // slot 33, 0x0074D0A0
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x0074FE30
    virtual bool ShouldShowInteractiveEffect();             // slot 37, 0x0074E940
    virtual unsigned char MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim,
                                        int flag);                   // slot 38, 0x0074F240
    virtual bool OnAnimationEvent(AnimationEvent *event, bool skip); // slot 46, 0x0074C360
    virtual void EventHandler(int event, int a, AIEventPayload payload, int b,
                              int c);                                   // slot 50, 0x0074D030
    virtual bool OnAnimEventAnimationDone(AnimationEvent *eventRecord); // slot 51, 0x0074D200
    virtual void PlayImpactSound(int weaponMaterial,
                                 Math::Vector4f *position); // slot 54, 0x0074C110
    virtual void OnAnimEventProjectileLoad();               // slot 60, 0x00751410
    virtual void SetLocation(CCArea *area, const Math::Vector4f *position,
                             int flag);                                                   // slot 62, 0x00750B10
    Math::Vector4f *GetNearestPointInList(Math::Vector4f *out, Math::Vector4f *position); // 0x0074F650
    virtual void RemoveFromArea();                                                        // slot 63, 0x00750A60
    virtual short GetAction(unsigned int index);                                          // slot 64, 0x0074C720
    virtual void AddToScene(Graphics::ISceneInstance *scene);                             // slot 65, 0x0074F7A0
    virtual int GetHealth();                                                              // slot 72, 0x00750F50
    virtual void SetCurrentHealth(int value, bool playEffects);                           // slot 73, 0x0074E8E0
    virtual int GetMaxHealth();                                                           // slot 74, 0x00750F60
    virtual void SetMaxHealth(int value);                                                 // slot 75, 0x00750F70
    virtual void ForScript_SetLocName(const LocString &locName);                          // slot 76, 0x0074CFC0
    virtual void SetShownInRoom(bool on);                                                 // slot 77, 0x0074BDC0
    virtual void SetActive(unsigned char active);                                         // slot 80, 0x0074F200
    virtual void UpdateAILevel();                                                         // slot 85, 0x0074D840
    virtual void RestoreState();                                                          // slot 86, 0x007500D0
    virtual void Update();                                                                // slot 87, 0x0074DA40
    virtual void AIUpdate(float dt);                                                      // slot 88, 0x0074D8C0
    virtual bool IsPickable();                                                            // slot 100, 0x00750ED0
    virtual bool IsUsableNow();                                                           // slot 101, 0x00750F90
    virtual bool CanGlow();                                                               // slot 103, 0x0074BCF0
    virtual bool IsWithinCameraRange();                                                   // slot 104, 0x0074CA20
    virtual bool IsRoomInView();                                                          // slot 105, 0x0074CA70
    virtual void UpdateInteractionMarker(bool force,
                                         bool highlightHeld); // slot 106, 0x0074CA80 (a bool: CCObject::SetVisible
                                                              // 0x0069AAA7 pushes a byte unextended)
    virtual float GetHeight(bool a);                          // slot 108, 0x00750F80
    virtual void SetGlow(int mode);                           // slot 110, 0x0074BD00
    // the message-receiver slots (table +0x18)
    virtual Messages::ClassInfo *GetClassInfo(); // 0x00750EB0
    virtual CCPlaceable *Clone();                // covariant: Clone 0x007528C0 is the return adjuster (slot 1 of the
                                                 // table at +0x18), the body is 0x00752850 (CloneObject, slot 5)
    virtual void RegisterClass();                // 0x00751140
    virtual void RegisterMessageHandlers();      // 0x00750AE0
    // own slots
    virtual int LoadTemplate(const ResRef *resref, bool flag,
                             ECBase::ECString *tag);          // slot 112, 0x0074BFB0
    virtual void FinishLoad(unsigned int flags);              // slot 113, 0x007528D0
    virtual LocString *GetLocString_0x590();                  // slot 114, 0x00750EF0
    virtual void SetLocString_0x590(const LocString *record); // slot 115, 0x00750F00
    // ItemPossessor's slots (table +0x440)
    virtual CCItem *FindItemByTag(ECBase::ECString *tag); // 0x0074CFA0
    virtual unsigned int GetOwnerId();                    // shared body 0x007EBCF0
    virtual ItemLocation *GetItemLocation();              // 0x007510D0
    virtual void OnItemAdded(CCItem *item);               // 0x0074BE00
    virtual void OnItemRemoved(CCItem *item);             // 0x0074FC60
    virtual void SetPlotDestination(bool value);          // 0x0069F1E0
    virtual void SetPlotGiver(bool flag);                 // 0x0074E6A0
    virtual CCPlaceable *AsPlaceable()                    // CGameObject slot 9: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual ItemPossessor *GetItemContainer() // CGameObject slot 13: 0x00750EC0 (folded with Store's and CCCreature's)
    {
        return this;
    }

    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo();                     // 0x0074BEA0
    static unsigned int BuildSaveTemplate(Gff4::RootedFile *registry); // 0x00751C30
    static void OnModelReadyCallback(unsigned int objectId,
                                     int failed); // 0x007520E0
    int BlocksSight();                            // 0x0067A670
    bool IsInventoryEmpty()                       // 0x006A4500
    {
        ItemLocation *loc = inventory.Get();
        return loc->ItemLocation::GetItemCount() == 0;
    }
    int InitFromTemplate(const ResRef *resref, unsigned int flags, ECBase::ECString *tag); // 0x0074BB30
    void ReleaseAnimationState();                                                          // 0x0074BB90
    bool DoorBlocks();                                                                     // 0x0074BCC0
    void SetIsBodyBag(int flag);                                                           // 0x0074BD70
    void SetRoomSeenState(int *state);                                                     // 0x0074BDE0
    void UpdateTurn(float dt);                                                             // 0x0074CE50
    bool HandleMessage(const ::DisplayFloatyMessage &message);                             // 0x0074BE30
    void PlayOpenContainerSound();                                                         // 0x0074C2B0
    void RefreshActionLabels(bool enabled);                                                // 0x0074C760
    void CacheBodyBagAppearanceType(CCCreature *creature);                                 // 0x0074CB30
    void GetBodyBagModelName(ECBase::ECString *out, CCCreature *creature);                 // 0x0074CB80
    float GetBodyBagPersonalSpace(CCCreature *creature);                                   // 0x0074CC30
    int GetPatchUseSpot(const Math::Vector4f *target, Math::Vector4f *out, float radius, Math::Vector4f *first,
                        Math::Vector4f *second, float *distanceSquared); // 0x0074DFB0
    float GetModelTopHeight();                                           // 0x0074CC80
    bool IsRemovedWhenDead();                                            // 0x0074D1B0
    bool HasLosMask();                                                   // 0x0074D250
    bool SetCollisionBlocking(bool blocking);                            // 0x0074D350
    void RaisePlaceableCollisionEvent(unsigned int creatureId);          // 0x0074DAA0
    void ApplyWalkPatch(unsigned short patchIndex, int mode);            // 0x0074DBA0
    bool Covers(float *point);                                           // 0x0074DC40
    void StampTrapPatch();                                               // 0x0074E5E0
    void UnstampTrapPatch();                                             // 0x0074E640
    void HandleEmptiedContainer();                                       // 0x0074E710
    void UpdateDoorCollision(bool forceOpenFade);                        // 0x0074E850
    bool HandleMessage(const ::InventoryClosedMessage &message);         // 0x0074E8D0
    void InitFields();                                                   // 0x0074EA90
    unsigned int LoadFromAreaInstance(CResGFF *gff, unsigned int *structHandle, Gff4::BlockRef *blockRef,
                                      unsigned int loadFlags,
                                      ECBase::ECString *tag); // 0x0074EFE0
    void RaiseTrapTriggeredEvent(unsigned int objectId,
                                 const Math::Vector4f *velocity); // 0x0074F900
    void ForScript_SetPlaceableState(int stateId, int immediate); // 0x0074F9D0
    void SnapToCurrentState();                                    // 0x0074FBC0
    void ForScript_SetTrapDetected(int value, bool flag);         // 0x0074FBD0
    void ForScript_SetPlaceableActionResult(unsigned int actionId, bool updateState,
                                            bool variation); // 0x0074FC10: SETPLACEABLEACTIONRESULT pushes both flags
                                                             // as setne results (0x0065EF35, 0x0065EF3D)
    bool HandleMessage(const ::AcquireItemMessage &message); // 0x0074FCC0
    bool LoadWalkPatches(CResGFF *gff, unsigned int *ref);   // 0x007500E0
    void CollectNodePoints();                                // 0x00751EA0
    void OnModelReady(int failed);                           // 0x00751FB0
    int LoadModel(const ECBase::ECString &modelName, int flags); // 0x00752600
    void InitBodyBagFromCreature(CCCreature *creature);          // 0x007526F0

    // own fields (the ItemPossessor sits at +0x440)
    SmartData::Attribute<bool> isPlaceable;          // +0x444 "IsPlaceable" (InitFields 0x0074EB02)
    SmartData::Attribute<TlkString> placeableName;   // +0x454 "PlaceableName" (0x0074EB6E)
    SmartData::Attribute<TlkString> primaryAction;   // +0x488 "PrimaryAction" (0x0074EBDA)
    SmartData::Attribute<TlkString> secondaryAction; // +0x4BC "SecondaryAction" (0x0074EC46)
    unsigned short appearance;                       // +0x4F0 (ReadFields 0x007507AD)
    ResRef artMode;                                  // +0x4F2 (ReadFields 0x0075074A): 0x41 bytes
    ResRef reservedResRef533;                        // +0x533 (CCPlaceable 0x00750E06): 0x41 bytes
    ECBase::ECString keyName;                        // +0x574 "KeyName" (ReadFields 0x007504C1)
    LocString locString590;                          // +0x590 (slot 114 returns it)
    LocString locPopupText;                          // +0x5B8 "LocPopupText" (ReadFields 0x00750500)
    int pickLock;                                    // +0x5E0 (ReadFields 0x007507CD)
    int keyRequired;                                 // +0x5E4 (0x007507EF)
    int autoRemoveKey;                               // +0x5E8 (0x0075046A)
    int trapDetected;                                // +0x5EC (ForScript_SetTrapDetected 0x0074FBE7)
    int reserved5F0;                                 // +0x5F0 (InitFields 0x0074EA90)
    int reserved5F4;                                 // +0x5F4 (InitFields 0x0074EA90)
    int trapDisarmable;                              // +0x5F8 (0x0075059A)
    int groundPile;                                  // +0x5FC (0x0075083E)
    int isBodyBag;                                   // +0x600 (SetIsBodyBag 0x0074BD70)
    int reserved604;                                 // +0x604 (InitFields 0x0074EA90)
    int reserved608;                                 // +0x608 (InitFields 0x0074EA90)
    int reserved60C;                                 // +0x60C (InitFields 0x0074EA90)
    unsigned char usesOwnRoom;                       // +0x610 (AIUpdate 0x0074D8E3)
    int dieWhenEmpty;                                // +0x614 (0x00750813)
    int cannotAddItems;                              // +0x618 (0x0075081B)
    unsigned char reserved61C;                       // +0x61C (InitFields 0x0074EA90)
    int isStatic;                                    // +0x620 (0x00750734)
    int noObjectId;                                  // +0x624 (InitFields 0x0074EF1D)
    int trapFlag;                                    // +0x628 (0x0075061C)
    int trapDetectable;                              // +0x62C (0x007505B9)
    int trapOneShot;                                 // +0x630 (0x00750639)
    int reserved634;                                 // +0x634 (InitFields 0x0074EA90)
    unsigned char baseType;                          // +0x638 (0x0075087D): a door when 1
    float turnRate;                                  // +0x63C (0x007508BF)
    unsigned char reserved640;                       // +0x640 (InitFields 0x0074EA90)
    int trapDetection;                               // +0x644 (0x007505E6)
    int trapDisarm;                                  // +0x648 (0x007505C7)
    unsigned char trapType;                          // +0x64C (0x00750652)
    int reserved650;                                 // +0x650 (copy ctor 0x00752110)
    PlaceableStateTable *stateTable;                 // +0x654 (0x00750927)
    unsigned short state;                            // +0x658 (0x007506DF)
    float roomDarkness;                              // +0x65C (AIUpdate 0x0074D91F)
    unsigned int trapCreator;                        // +0x660 (0x00750671)
    unsigned int lootableObjectId;                   // +0x664 (0x007506B4)
    unsigned short bodyBagAppearanceType;            // +0x668 (0x0074CB65)
    int health;                                      // +0x66C (GetHealth 0x00750F50)
    int maxHealth;                                   // +0x670 (GetMaxHealth 0x00750F60)
    float occlusionFactor;                           // +0x674 (SoundOcclusionCache::Query 0x00A2C913)
    SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>
        inventory;         // +0x678 "Inventory" (InitFields 0x0074EE4D; ctor 0x00750E49)
    int reserved688;       // +0x688 (InitFields 0x0074EA90)
    unsigned short action; // +0x68C (0x0074FC4F)
    // +0x690 (constructed by FixedArray::FixedArray 0x00455B30 at 0x00750E5B; ApplyWalkPatch 0x0074DBE4):
    // each element is a `new AreaGridEntry` from the .pwk file (0x007500E0) and the destructor
    // deletes them through FixedArray<AreaGridEntry *>::DeleteElements 0x0074D470
    FixedArray<Pathfinding::AreaGridEntry *> walkPatches;
    ECBase::ECDynArray<Math::Vector4f *> positionList; // +0x698 owned points (GetNearestPointInList 0x0074F66B;
                                                       // constructor 0x00750E6D)
    int roomId1;                                       // +0x6A8 (0x007509ED)
    int roomId2;                                       // +0x6AC (0x007509FF)
    int doorMoving;                                    // +0x6B0 (ForScript_SetPlaceableState 0x0074FA06)
    int reserved6B4;                                   // +0x6B4 (copy ctor 0x00752110)
    Resources resources;                               // +0x6B8 (ctor 0x00750E7D, dtor 0x00751348,
                                                       // LoadWalkPatches 0x007500E0)
    int treasureRank;                                  // +0x6BC (0x0075099B)
    int treasureCategory;                              // +0x6C0 (0x007509C1)
    unsigned int interactionMarker;                    // +0x6C4 (UpdateInteractionMarker 0x0074CAFC)
    float height;                                      // +0x6C8 (GetHeight 0x00750F80)
    unsigned char stateAnimationPlaying;               // +0x6CC (0x0074FA66)
    unsigned char collisionEventRaised;                // +0x6CD (0x0074DB08)
    int spawnHandled;                                  // +0x6D0 (SetLocation 0x00750B42)
    unsigned char loadFinished;                        // +0x6D4 (OnModelReady 0x007520A7)
    int collisionMask;                                 // +0x6D8 (0x0074F861)
    float targetFacing;                                // +0x6DC (SetFacingAngle 0x0074BB1B)
    unsigned char turning;                             // +0x6E0 (0x0074BB14)
    int roomSeenState;                                 // +0x6E4 (SetRoomSeenState 0x0074BDEE)
};
