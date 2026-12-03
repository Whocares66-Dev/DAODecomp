#pragma once
#include "NoWinClassMacros.h"
// PartyTactics: a creature's tactics presets and entries, a SmartObject
// (operator new(0xF4) in CCCreature::EnsurePartyTactics 0x006A9030, constructor
// 0x007B1120). Its attributes are registered by name in the constructor; the
// message handlers are registered through RegisterMessageHandlers 0x007B0D20.
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "PartyTacticEntry.h"
#include <vector>
#include <stddef.h>

namespace Gff4
{
class BlockRef;
class Template;
class RootedFile;
} // namespace Gff4
class DirtyPresetMessage;
class LoadPresetMessage;
class RefreshTacticsDataMessage;
class SavePresetMessage;
class SetBehaviourMessage;
class ValidateActionMessage;

class PartyTactics : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()         // 0x007AC3E0
    PartyTactics(unsigned int ownerId);          // 0x007B1120
    PartyTactics(const PartyTactics &other);     // 0x007B0F70
    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x007B09C0
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x007B1080
    virtual void RegisterClass();                // slot 2, 0x007B0EC0
    virtual void RegisterMessageHandlers();      // slot 3, 0x007B0D20
    virtual ~PartyTactics();                     // slot 4, 0x007B0CC0 (body 0x007B08D0)

    void AddPresetId(int presetId);       // 0x007AF4E0
    void *GetEntryAt(unsigned int index); // 0x007ADA40
    int GetPresetId();                    // 0x007ADAB0
    void Load(Gff4::BlockRef *root);      // 0x007AFBF0
    void Save(Gff4::BlockRef *gffStruct); // 0x007ADF40
    void ReadEntriesFromSave(void *saveBlock,
                             ECBase::ECDynArray<PartyTacticEntry *> *entryVector); // 0x007AF420
    void RefreshAllItems(bool flag);                                               // 0x007AD070
    void SetNumTactics(unsigned count);                                            // 0x007AFB70
    void SetPresetId(int presetId);                                                // 0x007ADB40

    bool HandleMessage_DirtyPresetMessage(void *message);        // 0x007AD100
    bool HandleMessage_LoadPresetMessage(void *message);         // 0x007AE4B0
    bool HandleMessage_RefreshTacticsDataMessage(void *message); // 0x007AD170
    bool HandleMessage_SavePresetMessage(void *message);         // 0x007AE780
    bool HandleMessage_SetBehaviourMessage(void *message);       // 0x007AD120
    bool HandleMessage_ValidateActionMessage(void *message);     // 0x007B0170
    void RegisterHandler_DirtyPresetMessage();                   // 0x007AD190
    void RegisterHandler_LoadPresetMessage();                    // 0x007AE850
    void RegisterHandler_RefreshTacticsDataMessage();            // 0x007AD290
    void RegisterHandler_SavePresetMessage();                    // 0x007AE8D0
    void RegisterHandler_SetBehaviourMessage();                  // 0x007AD210
    void RegisterHandler_ValidateActionMessage();                // 0x007B0810

    // 0x007AD0D0: the creature's tactics (CCCreature::tactics,
    // SmartData::Attribute<PartyTactics*> at +0xC00, Get()), or 0
    static PartyTactics *Of(unsigned int id);
    static void *EntryOf(int id, int index); // 0x007ADCF0
    static void CopyEntryValues(ECBase::ECDynArray<PartyTacticEntry *> *dst,
                                ECBase::ECDynArray<PartyTacticEntry *> *src); // 0x007AE160
    static void DefineSaveStructs(Gff4::Template *builder,
                                  Gff4::RootedFile *file); // 0x007AF850
    static bool __cdecl IsCommandValid(unsigned int creature, int target, int conditionBase, unsigned int command,
                                       unsigned int param,
                                       unsigned int item);                                              // 0x007B0040
    static bool __cdecl ListAbilities(unsigned int creature, int target, int conditionBase, void *out); // 0x007AED50
    static bool __cdecl ListBaseConditions(int target, void *out);                                      // 0x007AF570
    static bool __cdecl ListCommands(unsigned int creature, int target, int conditionBase, void *out);  // 0x007AFE80
    static bool ListConditions(int conditionBase, int target, std::vector<unsigned int> *ids,
                               std::vector<unsigned int> *objects); // 0x007AEB50
    static bool __cdecl ListItems(int target,
                                  std::vector<unsigned int> *out); // 0x007AF6C0
    static bool __cdecl ListModalAbilities(unsigned int creature,
                                           void *out); // 0x007AEF50
    static bool __cdecl ListTargets(unsigned int creature, std::vector<unsigned int> *ids,
                                    std::vector<unsigned int> *objects); // 0x007B0A80
    void ResizeEntries(ECBase::ECDynArray<PartyTacticEntry *> *entries,
                       unsigned n);                                            // 0x007AF2E0
    static unsigned int TargetTypeToAbilityTargetBit(unsigned int targetType); // 0x007AC000
    // thiscall: Save 0x007ADF40 passes this in ecx (the body does not read it)
    void WriteEntriesToSave(Gff4::BlockRef *saveBlock,
                            ECBase::ECDynArray<PartyTacticEntry *> *entryVector); // 0x007AD9B0

    unsigned int ownerId;               // +0x58: the creature's object id
    SmartData::Attribute<bool> enabled; // +0x5C
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                         SmartData::IndexedPointerMemberLookup>
        tacticsList; // +0x6C
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,
                         SmartData::IndexedMemberLookup>
        presetIdList;                                                          // +0x88
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry *> > customPresets; // +0xA4
    SmartData::Attribute<int> numCustomSlots;                                  // +0xB4
    SmartData::Attribute<int> presetIndex;                                     // +0xC4
    SmartData::Attribute<int> presetType;                                      // +0xD4
    SmartData::Attribute<bool> dirty;                                          // +0xE4

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::DirtyPresetMessage &message);
    bool HandleMessage(const ::LoadPresetMessage &message);
    bool HandleMessage(const ::RefreshTacticsDataMessage &message);
    bool HandleMessage(const ::SavePresetMessage &message);
    bool HandleMessage(const ::SetBehaviourMessage &message);
    bool HandleMessage(const ::ValidateActionMessage &message);
};

typedef char PartyTactics_ownerId_at_0x58[offsetof(PartyTactics, ownerId) == 0x58 ? 1 : -1];
typedef char PartyTactics_enabled_at_0x5C[offsetof(PartyTactics, enabled) == 0x5C ? 1 : -1];
typedef char PartyTactics_tacticsList_at_0x6C[offsetof(PartyTactics, tacticsList) == 0x6C ? 1 : -1];
typedef char PartyTactics_presetIdList_at_0x88[offsetof(PartyTactics, presetIdList) == 0x88 ? 1 : -1];
typedef char PartyTactics_customPresets_at_0xA4[offsetof(PartyTactics, customPresets) == 0xA4 ? 1 : -1];
typedef char PartyTactics_numCustomSlots_at_0xB4[offsetof(PartyTactics, numCustomSlots) == 0xB4 ? 1 : -1];
typedef char PartyTactics_dirty_at_0xE4[offsetof(PartyTactics, dirty) == 0xE4 ? 1 : -1];
typedef char PartyTactics_size_0xF4[sizeof(PartyTactics) == 0xF4 ? 1 : -1];
