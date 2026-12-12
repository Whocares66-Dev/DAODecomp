#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "ItemPossessor.h"
#include <stddef.h>
#include "Messages/ClassInfo.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "DefaultSet.h"
#include "Map.h"
#include "PartyStoredItem.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "Notifications.h"
#include "CCCreature.h"
#include "PartyMemberApproval.h"
#include "PartyPickerEntry.h"
#include "FollowerInfo.h"

#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros: they would rename the
                    // GetClassInfo/RegisterClass overrides (to ...A) and add
                    // two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif

class CCArea;
class CCItem;
class Inventory;
class PlotManager;
class PartyFollow;
class CCPlaceable;
class CCObject;
namespace Gff4
{
class BlockRef;
}
class LocString;
class PartyMemberRecord;
class SelectPartyMemberIndexMessage;
class SelectionIds;
class ApplyPartyPickerChangesMessage;
class HideAlertMessage;
class HideUberAlertMessage;
class SelectCharacterMessage;
class SelectNextCharacterMessage;
class SelectPreviousCharacterMessage;
class ToggleFullPartySelectMessage;
class ToggleHoldPartyMessage;
class ToggleRunWalkMessage;
class CCParty : public CGameObject, public SmartData::SmartObject, public ItemPossessor
{
    // bases at offsets: CGameObject +0x0, SmartData::SmartObject +0x18,
    // ItemPossessor +0x70
  public:
    virtual ~CCParty(); // slot 0, 0x0063BF40
    virtual Messages::ClassInfo *GetClassInfo()
    {
        return StaticClassInfo();
    }
    virtual ItemPossessor *GetItemContainer()
    {
        return static_cast<ItemPossessor *>(this);
    }
    virtual CCParty *Clone();               // covariant: Clone 0x0063A3B0 is the return adjuster (slot 1 of the
                                            // table at +0x18), the body is 0x0063A240 (CloneObject, slot 5)
    virtual void RegisterClass();           // 0x0063BA30
    virtual void RegisterMessageHandlers(); // override slot 3 of the table at
                                            // +24, matched, 0x0063B830
    virtual void OnNotify(void *message);   // Observer slot 0 (table at +0x20 0x00B05E58),
                                            // 0x00639F80 (library: CCParty::OnNotify)
    virtual CCItem *FindItemByTag(ECBase::ECString *tag); // override slot 1 of the table at +112, matched, 0x0062EC80
    virtual void SendInventoryFullTelemetry(const ItemMove *move); // 0x0062F820
    virtual unsigned int GetOwnerId();        // override slot 5 of ItemPossessor (+0x70), 0x00639DA0
    virtual ItemLocation *GetItemLocation();  // override slot 6 of the table at
                                              // +112, matched, 0x0062EC90
    virtual void OnItemAdded(CCItem *item);   // 0x006313A0
    virtual void OnItemRemoved(CCItem *item); // 0x00631470
    // matched methods not in the vtable listing above (exact signatures)
    CCParty(int playerId, unsigned int arg);
    CCParty(const CCParty &other);                          // CCParty_Clone
    int Add(unsigned int id);                               // 0x00637560
    void AddItemAbilityToMembers(CCItem *item);             // 0x0062FA70
    int AddToPool(unsigned int id, int state);              // 0x0063A020
    bool AppendToSelection(unsigned int id, int unused);    // 0x006355A0
    void BuildPartyPickerList();                            // 0x00638580
    void CatchUpMembers();                                  // 0x006326C0
    void ClearPartyPickerList();                            // 0x00636090
    bool CycleSelection(int step);                          // 0x00636CD0
    static int DefineSaveStruct(Gff4::RootedFile *param_1); // 0x006379B0
    bool Deselect(unsigned int id);                         // 0x00639DB0
    int EnsurePlotManager();                                // 0x0062EBC0
    void FillSelectedCreatures(
        SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup> *attr,
        ECBase::ECDynArray<unsigned int> &ids, unsigned char flag); // 0x00635A90
    bool FindMemberWithinRange2D(const Math::Vector4f *pos, float rangeSquared,
                                 unsigned int *outId);              // 0x00630120
    void FlipFormationSide();                                       // 0x0062EB50
    void SetApprovalEnabled(unsigned int id, bool enabled);         // 0x00635960
    int ForScript_AddNonPartyFollower(unsigned int id);             // 0x006342E0
    unsigned char ForScript_GetFollowPartyLeader(unsigned int key); // 0x00632A80
    int ForScript_GetFollowerApproval(unsigned int key);            // 0x006341C0
    int ForScript_GetFollowerState(unsigned int id);                // 0x00632810
    int ForScript_GetFollowerSubState(unsigned int id);             // 0x006328E0
    unsigned char ForScript_IsFollowerLocked(unsigned int id);      // 0x006329B0
    int ForScript_RemoveNonPartyFollower(unsigned int id);          // 0x00631E00
    void ForScript_RestoreFollowerInventory(CCCreature *follower,
                                            CCPlaceable *storage); // 0x00639290
    void ForScript_RestorePartyInventory(CCPlaceable *storage);    // 0x00639070
    void ForScript_SetFollowPartyLeader(unsigned int id,
                                        bool value); // 0x00632A20
    void ForScript_SetFollowerApprovalDescription(
        int id,
        const LocString &src); // 0x00631290: SETFOLLOWERAPPROVALDESCRIPTION 0x00661250 builds
                               // the LocString from the id at the call (LocString(unsigned)
                               // 0x004D1C70, then lea of the temporary, no /GS cookie: an
                               // argument converted to a reference parameter)
    void ForScript_SetFollowerLocked(unsigned int id,
                                     unsigned char value);          // 0x00632950
    void ForScript_SetFollowerSubState(unsigned int id, int value); // 0x00632880
    void ForScript_ShowDeathScreen(bool show);                      // 0x0062EBA0
    void ForScript_StoreFollowerInventory(CCCreature *follower,
                                          CCPlaceable *target); // 0x00638EB0
    void ForScript_StorePartyInventory(CCPlaceable *target);    // 0x00638D10
    void ForceReplan();                                         // 0x0062EB90
    void MoveGroupTo(Math::Vector4f *point, bool run);          // 0x006389F0
    void ForgetStoredItem(unsigned int itemId);                 // 0x00636250
    void GatherMemberRooms(ECBase::ECDynArray<int> *out,
                           bool flag);                                                                    // 0x00635FD0
    int GetActiveCount();                                                                                 // 0x0062F9D0
    unsigned int GetCommonEffectFlags();                                                                  // 0x0062FFC0
    CCArea *GetControlledArea();                                                                          // 0x0062FD10
    ECBase::ECString *GetDogNameString();                                                                 // 0x0062ED50
    ECBase::ECString *GetFirstNameString();                                                               // 0x0062ECA0
    bool GetFollowerFormationPositionForControlled(unsigned int followerId, Math::Vector4f *outPosition); // 0x00632BB0
    int GetFollowerSlot(unsigned int a, unsigned int b);                                                  // 0x00631D90
    bool GetFollowerWouldBeLocation(unsigned int a, unsigned int b, Math::Vector4f *out);                 // 0x00632640
    ECBase::ECString GetFullNameString();                                                                 // 0x0062ECC0
    unsigned int GetHero();                                                                               // 0x0062F390
    void WriteToSave();                                                                                   // 0x006343A0
    ECBase::ECString *GetLastNameString();                                                                // 0x0062ECB0
    int GetPartyPoolCount();                                                                              // 0x0062F9B0
    void GetSelectionFiltered(unsigned int flags,
                              std::vector<CCCreature *> *out);                            // 0x006360C0
    bool HandleMessage_ApplyPartyPickerChangesMessage(void *message);                     // 0x00636F50
    bool HandleMessage_HideAlertMessage(HideAlertMessage *message);                       // 0x0062F220
    bool HandleMessage_HideUberAlertMessage(void *msg);                                   // 0x0062F240
    bool HandleMessage_SelectCharacterMessage(SelectCharacterMessage *message);           // 0x00639F90
    bool HandleMessage_SelectNextCharacterMessage(int message);                           // 0x00636E20
    bool HandleMessage_SelectPartyMemberIndexMessage(SelectPartyMemberIndexMessage *msg); // 0x00639FB0
    bool HandleMessage_SelectPreviousCharacterMessage(void *message);                     // 0x00636E30
    bool HandleMessage_ToggleFullPartySelectMessage(void *message);                       // 0x00636E40
    bool HandleMessage_ToggleHoldPartyMessage(void *message);                             // 0x0062F1F0
    bool HandleMessage_ToggleRunWalkMessage(void *message);                               // 0x0062EC60
    int IndexOfActiveMember(unsigned int value);                                          // 0x00631850
    bool IsInCamp();                                                                      // 0x0062F250
    int IsInParty(unsigned int id);                                                       // 0x00631830
    int IsInPartyPool(unsigned int value);                                                // 0x006316F0
    int IsNonPartyFollower(unsigned int id);                                              // 0x00631870
    bool IsObjectInMemberRoom(CCObject *obj);                                             // 0x00637460
    bool IsPerceivingHostiles();                                                          // 0x0062F9F0
    bool IsSelected(unsigned int id);                                                     // 0x006316D0
    void Load();                                                                          // 0x00637D50
    void LoadFromSave(Gff4::BlockRef *savedParty);                                        // 0x0062F320
    void ModifyFollowerApproval(int param_1, int param_2);                                // 0x006311A0
    void OnSelectionChanged();                                                            // 0x00637220
    static void __stdcall RebuildSelectionIds(
        ECBase::ECDynArray<unsigned int> &ids,
        SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                             SmartData::IndexedPointerMemberLookup> &objects); // 0x00634260
    void RebuildBar();                                                         // 0x00635B60
    void RebuildSelectedCreatures();                                           // 0x00635B40
    void RefreshMembers();                                                     // 0x00630040
    void RegisterHandler_ApplyPartyPickerChangesMessage();                     // 0x00639830
    void RegisterHandler_HideAlertMessage();                                   // 0x006309A0
    void RegisterHandler_HideUberAlertMessage();                               // 0x00630A00
    void RegisterHandler_SelectCharacterMessage();                             // 0x0063A2B0
    void RegisterHandler_SelectNextCharacterMessage();                         // 0x006396B0
    void RegisterHandler_SelectPartyMemberIndexMessage();                      // 0x0063A330
    void RegisterHandler_SelectPreviousCharacterMessage();                     // 0x00639730
    void RegisterHandler_ToggleFullPartySelectMessage();                       // 0x006397B0
    void RegisterHandler_ToggleHoldPartyMessage();                             // 0x00630920
    void RegisterHandler_ToggleRunWalkMessage();                               // 0x00630A60
    void RegisterWithTokenManager();                                           // 0x006310C0
    void ReleaseInactivePortraits();                                           // 0x006317A0
    int Remove(unsigned int id, int force);                                    // 0x006377E0
    int RemoveFromPartyPool(unsigned int id, bool force);                      // 0x0063B8B0
    void RemoveItemAbilityFromMembers(CCItem *item);                           // 0x0062FB40
    void RemoveMembersAreaEntries();                                           // 0x006300B0
    void RestoreSelection();                                                   // 0x00638560
    void Select(unsigned int id, bool add);                                    // 0x00639E50
    void SelectAllControllable();                                              // 0x00635860
    void SelectFirstControllable();                                            // 0x00636C00
    void SetBackpackSort(int sort);                                            // 0x00630380
    void SetControlled(unsigned int id);                                       // 0x0062F260
    void SetFollowerState(unsigned int id, int state);                         // 0x0063B9A0
    void SetHero(CCCreature *creature);                                        // 0x00630240
    void SetLeader(unsigned int id);                                           // 0x00636180
    bool SetSelection(ECBase::ECDynArray<unsigned int> *ids,
                      bool clearFirst); // 0x00635630
    unsigned char SetSelection(unsigned int id, unsigned char click,
                               int arg);    // 0x006368F0
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()    // StaticClassInfo 0x0062EF80
    void Update(float dt);                  // 0x00630F60
    void UpdateHostileIndicators(float dt); // 0x00633E10
    void UpdateInactivePortraits();         // 0x00631710
    void UpdateMemberGuiStats();            // 0x0062FD60
    void UpdatePortraitsForArea();          // 0x00631EB0
    void UpdateSurvival();                  // 0x00631F30
    template <class T>
    static ECBase::ECDynArray<T> VectorUniqueDifference(ECBase::ECDynArray<T> *exclude, ECBase::ECDynArray<T> *source);
    // data members at their structs.csv offsets; the bytes between stay unkNNN
    // until a function proves them
    SmartData::Attribute<unsigned int> partyPickerGuiStatus; // +0x74
    SmartData::Attribute<bool> autoLevelDefault;             // +0x84
    SmartData::Attribute<bool> quickbarLocked;               // +0x94
    SmartData::Attribute<bool> holdPositions;                // +0xA4
    SmartData::Attribute<float> quickbarExpandValue;         // +0xB4
    int maxLevel;                                            // +0xC4
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> members; // +0xC8
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >,
                         SmartData::IndexedMemberLookup>
        memberSelected; // +0xE4
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> summons; // +0x100
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >,
                         SmartData::IndexedMemberLookup>
        summonSelected; // +0x11C
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> unk138;                // +0x138
    SmartData::Attribute<int> selectableMemberCount;                       // +0x154
    SmartData::Attribute<int> selectedCount;                               // +0x164
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> selectedChar; // +0x174
    ECBase::ECDynArray<unsigned int> selectedIds;                          // +0x184
    SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                         SmartData::IndexedPointerMemberLookup>
        selectedCreatures;                                           // +0x194
    SmartData::Attribute<unsigned int> maxMembers;                   // +0x1B0
    SmartData::Attribute<int> survivalSkill;                         // +0x1C0
    SmartData::Attribute<bool> capturedOnDeath;                      // +0x1D0
    int owningPlayerId;                                              // +0x1E0
    int joinGroupId;                                                 // +0x1E4
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> leader; // +0x1E8
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> hero;   // +0x1F8
    unsigned int controlledIdAcrossLoad;                             // +0x208
    Inventory *inventory;                                            // +0x20C
    PlotManager *plotManager;                                        // +0x210
    ECBase::ECDynArray<PartyMemberRecord *> memberRecords;           // +0x214
    float followAccumulator;                                         // +0x224
    float sideFlipTimer;                                             // +0x228
    PartyFollow *partyFollow;                                        // +0x22C
    unsigned char unk230[0x4];
    ECBase::ECDynArray<unsigned int> activePartyIds; // +0x234
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> poolMembers; // +0x244
    ECBase::ECDynArray<unsigned int> nonPartyFollowerIds;        // +0x260
    SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                         SmartData::IndexedPointerMemberLookup>
        partyPickerList; // +0x270
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup> trackedCreatures; // +0x28C
    ECBase::ECHashMap<unsigned int, FollowerInfo> followerStates;     // +0x2A8
    SmartData::Attribute<bool> inCamp;                                // +0x2E0
    ECBase::ECDynArray<unsigned int> seenLines;                       // +0x2F0
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                         SmartData::IndexedPointerMemberLookup>
        approval;                // +0x300
    int unk31C;                  // +0x31C
    float unk320;                // +0x320
    float unk324;                // +0x324
    float unk328;                // +0x328
    int unk32C;                  // +0x32C
    Notifications notifications; // +0x330 (0xE4): CCParty::CCParty constructs it
                                 // (0x0063A81E call Notifications::Notifications, ecx =
                                 // esi+0x330); ADJUSTFOLLOWERAPPROVAL 0x006610D0 calls
                                 // AddApprovalChange on party+0x330
    struct Survival
    {
        __forceinline Survival() : survivalSet(0)
        {
        }
        int survivalLevel;
        DefaultSet<unsigned long> survivalSet;
        int survivalTotal;
        float survivalRangeScaled;
        struct
        {
            unsigned char low5 : 5;
            unsigned char hasTrack : 1;
            unsigned char unused : 2;
        } survivalFlags;
    } survival;                                     // +0x414, shared base of the fields used by FindPerceptionNewcomers
    Map<unsigned int, PartyStoredItem> storedItems; // +0x434
    unsigned char formationSide;                    // +0x450
    unsigned char unk451[0x3];
    static const float s_replanSeconds;
    ECBase::ECString firstName;         // +0x454
    ECBase::ECString lastName;          // +0x470
    ECBase::ECString dogName;           // +0x48C
    unsigned char runWalk;              // +0x4A8 (save field SavegamePartyRunInDriveMode, 16294)
    unsigned char inventoryFullFlag;    // +0x4A9
    unsigned char heroEquipmentChanged; // +0x4AA
    bool inventoryFullTelemetrySent;    // +0x4AB
    unsigned char unk4AC[0x4];

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::ApplyPartyPickerChangesMessage &message);
    bool HandleMessage(const ::HideAlertMessage &message);
    bool HandleMessage(const ::HideUberAlertMessage &message);
    bool HandleMessage(const ::SelectCharacterMessage &message);
    bool HandleMessage(const ::SelectNextCharacterMessage &message);
    bool HandleMessage(const ::SelectPartyMemberIndexMessage &message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage &message);
    bool HandleMessage(const ::ToggleFullPartySelectMessage &message);
    bool HandleMessage(const ::ToggleHoldPartyMessage &message);
    bool HandleMessage(const ::ToggleRunWalkMessage &message);
};
