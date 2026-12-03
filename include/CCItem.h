#pragma once
#include "NoWinClassMacros.h"
// CCItem: RTTI bases CCObject (+0) and CItem (+0x440, its own vftable
// 0x00B1C4E4); sizeof 0x700 (structs.csv: operator new(0x700) in
// CreateFromTemplate, 0x00757ED5; constructor 0x00756A40). The vftable
// 0x00B1C61C has 117 slots: CCObject's 112 and five of its own (112..116). Own
// fields are declared at their structs.csv offsets, each with the instruction
// that proves it there.
#include "CCObject.h"
#include "CItem.h"
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include <vector>

class CResGFF;
class CCCreature;
class CScriptEvent;
class AttachRuneToItemMessage;
namespace Gff4
{
class Template;
}

class DetachRuneFromItemMessage;
class RepairItemMessage;
class CCItem : public CCObject, public CItem
{
  public:
    // The exe's overloaded name for the message handlers (the template arguments
    // of the handler RTTI carry it); the bodies are the HandleMessage_<Message>
    // functions below.
    bool HandleMessage(const AttachRuneToItemMessage &message);
    bool HandleMessage(const DetachRuneFromItemMessage &message);
    bool HandleMessage(const RepairItemMessage &message);
    CCItem(int id, int baseItem); // 0x00756A40
    CCItem(const CCItem &other);  // 0x00756DA0
    virtual ~CCItem();            // 0x00755F60 (scalar deleting 0x007564F0)

    // overrides of CCObject's slots (CCItem's table 0x00B1C61C)
    virtual void SaveToStruct(void *saveBlock); // slot 21, 0x00754020
    virtual unsigned char LoadPlacementFromStruct(void *gff4Struct,
                                                  int b); // slot 22, 0x007545F0
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x007572D0
    virtual int LoadFromStruct(void *saveStruct); // slot 34, 0x00758340
    virtual CCArea *GetArea();                    // slot 40, 0x00753030
    virtual void EventHandler(int event, int a, void *data, int b,
                              int c); // slot 50, 0x00753B10
    virtual void *GetModelObject();   // slot 67, 0x00753E70
    virtual int AsItem()              // CGameObject slot 5: Stub::ReturnThis 0x0079AF30
    {
        return (int)this;
    }
    virtual void RestoreState()
    {
    } // slot 86 (the folded no-op 0x005BDCF0)
    virtual void Update();                             // slot 87, 0x00752B40
    virtual void ForScript_DestroyObject(int param_1); // slot 102, 0x00752C90
    // the message-receiver slots (table +0x18)
    virtual Messages::ClassInfo *GetClassInfo(); // 0x00756270
    virtual CCItem *Clone();                     // covariant: Clone 0x00758330 is the return adjuster (slot 1 of the
                                                 // table at +0x18), the body is 0x007582C0 (CloneObject, slot 5)
    virtual int RegisterClass();                 // 0x00759F80
    virtual void RegisterMessageHandlers();      // 0x00759F50
    // CItem's slot 1 (table +0x440)
    virtual void SetBaseItem(unsigned short baseItem); // 0x00752B10
    // own slots
    virtual int LoadTemplate(void *resref, bool flag,
                             void *tagInfo);            // slot 112, 0x00755820
    virtual int LoadModel(void *modelName, int unused); // slot 113, 0x007539B0
    virtual void ReleaseAnimation();                    // slot 114, 0x00752B80
    virtual void SetStackSize(int size);                // slot 115, 0x00752BA0
    virtual int ReadEntryFields(CResGFF *gff,
                                unsigned int *structHandle); // slot 116, 0x00753710

    static Messages::ClassInfo s_classInfo;
    __declspec(noinline) static Messages::ClassInfo *StaticClassInfo()
    {
        DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
    } // 0x00752DC0
    static void __cdecl SaveSchema(Gff4::Template *schema,
                                   void *arg2); // 0x007570F0
    static CCItem *CreateFromTemplate(void *resref,
                                      void *tagStruct); // 0x00757EB0
    static bool __cdecl CreateItemsFromTemplate(void *resref, void *tag, int stackSize,
                                                std::vector<CCItem *> *outItems); // 0x007595A0
    static void RemoveAllEffectsCallback(void *item);                             // 0x0069EC40
    static void ApplyAllEffectsCallback(void *item);                              // 0x0069EC50
    static unsigned char IsDroppableByte(CCItem *item);                           // 0x006A4440
    int GetReservationCount();                                                    // 0x006A9600
    bool HasReservation(unsigned int creatureId);                                 // 0x006AE360
    void ReleaseReservation(unsigned int creatureId);                             // 0x006AEC10
    void AddReservationIfAbsent(unsigned int id);                                 // 0x007A83C0
    ECBase::ECString GetIconName();                                               // 0x00743990
    LocString GetDescription();                             // 0x007141A0 (a copy of the Description attribute's string)
    unsigned int GetRuneSlotCount();                        // 0x00753D90
    void SetUnique(int unique);                             // 0x00752BD0
    void SetIrremovable(bool value);                        // 0x00752BF0
    void SetIndestructible(bool value);                     // 0x00752C30
    int GetBaseItemType();                                  // 0x00752C70
    bool GetShowMaterial();                                 // 0x00752C80
    void SetMaterialType(int type);                         // 0x00756540
    bool HandleMessage_RepairItemMessage(void *message);    // 0x00752CD0
    bool IsCurrentVfxProperty(int propertyId);              // 0x00752D60
    void SetAbilityId(unsigned int id);                     // 0x00752D80
    void SetDescription(LocString description);             // 0x00752E20
    void InitDefaults(int baseItem);                        // 0x00752E90
    int GetMaxStackSize();                                  // 0x00753070
    unsigned int GetStatColumnHash(int statId);             // 0x007530A0
    int GetSoundVariation();                                // 0x00753170
    int GetRequirementCount();                              // 0x007531C0
    void SetDamaged(int value);                             // 0x00753250
    int GetPiercingType();                                  // 0x007532A0
    unsigned int GetRuneSlotMask();                         // 0x007532D0
    void SetPropertyEffectId(unsigned index, int effectId); // 0x00753670
    void SetPropertyVfxId(unsigned index, int vfxId);       // 0x007536C0
    int LoadFromListEntry(CResGFF *gff, unsigned int *entry); // 0x00753800
    void ClearPropertyEffectIds();                            // 0x00753BE0
    bool IsStackable();                                       // 0x00753C60
    int GetMaterialTypeMaterial();                            // 0x00753C90
    float GetStat(int statId);                                // 0x00753CE0
    void RegisterHandler_AttachRuneToItemMessage();           // 0x00759E50
    void RegisterHandler_DetachRuneFromItemMessage();         // 0x00759ED0
    void RegisterHandler_RepairItemMessage();                 // 0x00753FA0
    void RegisterDataTree();                                  // 0x007546F0
    void GetRequirement(int index, int *property, float *value,
                        CCCreature *creature); // 0x00755270
    void RecalculateCost();                    // 0x00755430
    void SumPropertyPower(int propertyId, int *sum,
                          char includeRunes); // 0x007556D0
    bool CanMergeWith(CCItem *other);         // 0x00755A70
    int CanStack(void *other);                // 0x00755CB0
    bool MergeStack(CCItem *other);           // 0x00755D10
    bool IgnoresRequirements();               // 0x00755E50
    void RemoveProperty(int propertyId);      // 0x007562E0
    bool AddProperty(int propertyId, int power, int effectId,
                     int vfxId); // 0x00756800
    void CollectProperties(ECBase::ECDynArray<int> *out,
                           char includeRunes); // 0x00756950
    void RemovePropertyVfx(CCItem *item);      // 0x007579F0
    void RemoveCreatedEffects(CCObject *wearer,
                              unsigned int creatorId);              // 0x00757B90
    void RemovePropertyEffects(CCObject *creature, unsigned index); // 0x00757CF0
    void BuildOnHitEvents(std::vector<CScriptEvent *> *events, unsigned int *a,
                          unsigned int b);                 // 0x00757FC0
    void QueueOnHitEvents(unsigned int a, unsigned int b); // 0x00758180
    int CopyFrom(CCItem *src, int flag);                   // 0x007589D0
    void ApplyPropertyVfx(void *item, int index, unsigned int propertyId,
                          int power);                                             // 0x00758FD0
    void ApplyProperty(CCObject *target, CCObject *item, int index);              // 0x00759190
    CCItem *SplitOff(int count);                                                  // 0x00759740
    bool ApplyLastOnHitPropertyVfx(CCItem *outerItem);                            // 0x00759880
    void ApplyProperties(CCObject *wearer, CCObject *outerItem);                  // 0x00759A40
    bool HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage *msg);     // 0x00759B00
    bool HandleMessage_DetachRuneFromItemMessage(DetachRuneFromItemMessage *msg); // 0x00759C60

    // own fields (CItem ends at +0x4A8)
    unsigned int wearerId;   // +0x4A8: the creature wearing it, -1 when not
                             // (InitDefaults 0x00752F5C)
    int reserved4AC;         // +0x4AC (InitDefaults 0x00752F60, CopyFrom 0x007589D0)
    unsigned char droppable; // +0x4B0 (SaveToStruct 0x00754071)
    unsigned char stealable; // +0x4B1 (0x007540A0)
    char pad_4B2[0x4B4 - 0x4B2];
    unsigned int bodyTintMaskOverride; // +0x4B4 (CAppearance::SetSlotFromItem 0x00748E2C)
    unsigned int bodyTintOverride;     // +0x4B8 (0x00748E36)
    // inline accessors ReadFields 0x007572D0 reads and writes through (the
    // register and stack-slot choices there match only with them): invSubgroup
    // 0x00757433, droppable 0x0075789D, CItem's tint 0x007575AE, heraldry
    // 0x00757587 and variation 0x0075750A
    __forceinline int GetInvSubgroup() const
    {
        return invSubgroup;
    }
    __forceinline void SetInvSubgroup(int value)
    {
        invSubgroup = value;
    }
    __forceinline void SetDroppable(bool value)
    {
        droppable = value;
    }
    __forceinline int GetTintOverride() const
    {
        return tintOverride;
    }
    __forceinline unsigned char GetHeraldry() const
    {
        return heraldry;
    }
    __forceinline unsigned char GetVariation() const
    {
        return variation;
    }
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup>
        runeSlots;                                      // +0x4BC "RuneSlots", constructor 0x00635000
    SmartData::Attribute<unsigned int> runeSlotMask;    // +0x4D8 "RuneSlotMask"
    ItemLocation *location;                             // +0x4E8: the location holding it (InitDefaults 0x00752F56;
                                                        // SetDamaged 0x00753283 calls its slot 0x28)
    SmartData::Attribute<int> baseItemId;               // +0x4EC "BaseItemID"
    SmartData::Attribute<int> materialType;             // +0x4FC "MaterialType"
    SmartData::Attribute<int> materialProgression;      // +0x50C "MaterialProgression"
    SmartData::Attribute<TlkString> description;        // +0x51C "Description"
    SmartData::Attribute<int> sizeX;                    // +0x550 "SizeX"
    SmartData::Attribute<int> sizeY;                    // +0x560 "SizeY"
    SmartData::Attribute<ECBase::ECString> icon;        // +0x570 "Icon"
    SmartData::Attribute<unsigned int> equippableSlots; // +0x598 "EquippableSlots"
    SmartData::Attribute<int> cost;                     // +0x5A8 "Cost"
    int baseCost;                                       // +0x5B8 (RecalculateCost 0x007554AC)
    int invSubgroup;                                    // +0x5BC (ReadFields 0x00757433)
    SmartData::Attribute<unsigned int> storeFlag;       // +0x5C0 "StoreFlag"
    SmartData::Attribute<bool> defaultAmmo;             // +0x5D0 "DefaultAmmo"
    SmartData::Attribute<int> damaged;                  // +0x5E0 "Damaged"
    SmartData::Attribute<int> stackSize;                // +0x5F0 "StackSize"
    SmartData::Attribute<unsigned int> stackingGroupId; // +0x600 "StackingGroupID"
    SmartData::Attribute<int> unique;                   // +0x610 "Unique"
    SmartData::Attribute<bool> newlyAcquired;           // +0x620 "NewlyAcquired"
    SmartData::Attribute<bool> irremovable;             // +0x630 "Irremovable"
    SmartData::Attribute<bool> indestructible;          // +0x640 "Indestructible"
    SmartData::Attribute<bool> infiniteStock;           // +0x650 "InfiniteStock"
    SmartData::Attribute<unsigned int> abilityId;       // +0x660 "AbilityID"
    SmartData::Attribute<int> recipeId;                 // +0x670 "RecipeID"
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,
                         SmartData::IndexedMemberLookup>
        properties; // +0x680 "Properties"
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,
                         SmartData::IndexedMemberLookup>
        propertyPowers;                        // +0x69C "PropertyPowers"
    ECBase::ECDynArray<int> propertyEffectIds; // +0x6B8 (constructor 0x00756D3B)
    ECBase::ECDynArray<int> propertyVfxIds;    // +0x6C8 (constructor 0x00756D47)
    int currentVfxPropertyId;                  // +0x6D8 (IsCurrentVfxProperty 0x00752D66); 200000
                                               // when none
    unsigned int currentVfxPower;              // +0x6DC (ApplyPropertyVfx 0x00759073)
    int baseItemType;                          // +0x6E0 (GetBaseItemType 0x00752C70)
    int showMaterial;                          // +0x6E4 (GetShowMaterial 0x00752C80)
    bool dataTreeRegistered;                   // +0x6E8 (RegisterDataTree 0x00754719)
    char pad_6E9[0x6EC - 0x6E9];
    ECBase::ECDynArray<unsigned int> reservations; // +0x6EC (constructor 0x00756D58; GetReservationCount
                                                   // 0x006A9600)
    char pad_6FC[0x700 - 0x6FC];
};

typedef char CCItem_CItem_at_0x440[offsetof(CCItem, wearerId) == 0x4A8 ? 1 : -1];
typedef char CCItem_baseItemRow_at_0x464[offsetof(CCItem, baseItemRow) == 0x464 ? 1 : -1];
typedef char CCItem_runeSlots_at_0x4BC[offsetof(CCItem, runeSlots) == 0x4BC ? 1 : -1];
typedef char CCItem_location_at_0x4E8[offsetof(CCItem, location) == 0x4E8 ? 1 : -1];
typedef char CCItem_description_at_0x51C[offsetof(CCItem, description) == 0x51C ? 1 : -1];
typedef char CCItem_properties_at_0x680[offsetof(CCItem, properties) == 0x680 ? 1 : -1];
typedef char CCItem_propertyEffectIds_at_0x6B8[offsetof(CCItem, propertyEffectIds) == 0x6B8 ? 1 : -1];
typedef char CCItem_reservations_at_0x6EC[offsetof(CCItem, reservations) == 0x6EC ? 1 : -1];
typedef char CCItem_size_0x700[sizeof(CCItem) == 0x700 ? 1 : -1];
