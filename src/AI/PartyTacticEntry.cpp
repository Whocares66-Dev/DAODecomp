// The original translation unit of the object 0x007ACCA0..0x007B1650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "PartyTacticEntry.h"
#include "CCParty.h"
#include "CCItem.h"
#include "ItemTemplate.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "SavePresetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CRules.h"
#include "Gff4/ZeroWordDefault.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRefScalarSetters.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "DirtyPresetMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "SetBehaviourMessage.h"
#include "LoadPresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/DataStream.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#include <vector>
#include "Game/ScriptConstants.h"

Messages::ClassInfo PartyTactics::s_classInfo = {-1, 0};

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PresetIds;

typedef SmartData::Attribute<int> IntAttr;

typedef ECBase::ECDynArray<PartyTacticEntry *> TacticArray;

static inline IntAttr &PresetIdAt(PresetIds &ids, unsigned int i)
{
    IntAttr *const &first = ids.RawFirstRef();
    IntAttr *const &last = ids.RawLastRef();
    const PresetIds::size_type count = first ? last - first : 0;
    if (i < count)
        return first[i];
    return PresetIds::s_default;
}

extern CRules *g_rules;

template __declspec(noinline) void std::vector<TacticArray>::resize(unsigned int);

// FUNCTION: 0x0062F680 ECBase::ECDynArray<CCItem *>::At

extern template ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();
extern template SmartData::Attribute<ECBase::ECString>::Attribute(const ECBase::ECString &);
extern template SmartData::Attribute<unsigned int>::Attribute(const unsigned int &);
extern template SmartData::Attribute<int>::Attribute(const int &);
extern template SmartData::Attribute<ECBase::ECString>::~Attribute();
extern template SmartData::Attribute<bool>::~Attribute();
extern template SmartData::Attribute<unsigned int>::~Attribute();
extern template SmartData::Attribute<int>::~Attribute();
typedef std::list<std::pair<const unsigned int, Messages::MessageFactoryEntry> > FactoryHashList;
extern template void std::vector<unsigned int>::_Insert_n(std::vector<unsigned int>::iterator,
                                                          std::vector<unsigned int>::size_type, const unsigned int &);
extern template void std::vector<int>::_Insert_n(std::vector<int>::iterator, std::vector<int>::size_type, const int &);
typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>::_Mybase FactoryHashBase;
extern template FactoryHashBase::iterator FactoryHashBase::lower_bound(const unsigned int &);
typedef std::vector<SmartData::Attribute<int> > IntAttrVec;
extern template void IntAttrVec::_Insert_n(IntAttrVec::iterator, IntAttrVec::size_type,
                                           const SmartData::Attribute<int> &);
extern template void std::vector<Gff4::Field>::_Insert_n(std::vector<Gff4::Field>::iterator,
                                                         std::vector<Gff4::Field>::size_type, const Gff4::Field &);
extern template FactoryHashList::iterator FactoryHashList::erase(FactoryHashList::iterator, FactoryHashList::iterator);
typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>::_Mybase::_Myvec FactoryHashVec;

// FUNCTION: 0x007ABEC0
void PartyTacticEntry::Reset()
{
    enabled.Set(true);
    target.Set(0);
    condition.Set(0);
    command.Set(0);
    commandParam.Set(0);
    commandItem.Set(-1);
    itemName.Set(L"");
    itemIcon.Set(L"");
    itemResRef.Assign(L"");
    itemTag.Assign(L"");
}

// FUNCTION: 0x007AC000
unsigned int PartyTactics::TargetTypeToAbilityTargetBit(unsigned int targetType)
{
    unsigned int result = 2;
    if (targetType == 1)
    {
        return 1;
    }
    if (targetType == 3)
    {
        result = 4;
    }
    return result;
}

Messages::ClassInfo DirtyPresetMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC020_DirtyPresetMessage_GetType.cpp
// FUNCTION: 0x007AC020
Messages::ClassInfo *DirtyPresetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC060_DirtyPresetMessage_InitType.cpp
// FUNCTION: 0x007AC060
void DirtyPresetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

Messages::ClassInfo LoadPresetMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC0C0_LoadPresetMessage_GetType.cpp
// FUNCTION: 0x007AC0C0
Messages::ClassInfo *LoadPresetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC100_LoadPresetMessage_InitType.cpp
// FUNCTION: 0x007AC100
void LoadPresetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

Messages::ClassInfo SavePresetMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC160_SavePresetMessage_GetType.cpp
// FUNCTION: 0x007AC160
Messages::ClassInfo *SavePresetMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC1A0_SavePresetMessage_InitType.cpp
// FUNCTION: 0x007AC1A0
void SavePresetMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

Messages::ClassInfo SetBehaviourMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC200_SetBehaviourMessage_GetType.cpp
// FUNCTION: 0x007AC200
Messages::ClassInfo *SetBehaviourMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC240_SetBehaviourMessage_InitType.cpp
// FUNCTION: 0x007AC240
void SetBehaviourMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

Messages::ClassInfo RefreshTacticsDataMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC2A0_RefreshTacticsDataMessage_GetType.cpp
// FUNCTION: 0x007AC2A0
Messages::ClassInfo *RefreshTacticsDataMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC2E0_RefreshTacticsDataMessage_InitType.cpp
// FUNCTION: 0x007AC2E0
void RefreshTacticsDataMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DirtyPresetMessage::Read(Messages::DataStream *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DirtyPresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DirtyPresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DirtyPresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DirtyPresetMessage::vf20(int, int, int, int)
{
}

Messages::ClassInfo ValidateActionMessage::s_classInfo = {-1, 0};

// From src/Messaging/0x007AC340_ValidateActionMessage_GetType.cpp
// FUNCTION: 0x007AC340
Messages::ClassInfo *ValidateActionMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x007AC380_ValidateActionMessage_InitType.cpp
// FUNCTION: 0x007AC380
void ValidateActionMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x007AC3E0
inline Messages::ClassInfo *PartyTactics::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// FUNCTION: 0x007AC440 ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry *> >::At

// From src/Messaging/0x007AC480_DirtyPresetMessage_Create.cpp
// FUNCTION: 0x007AC480
Messages::Message *DirtyPresetMessage::Create()
{
    DirtyPresetMessage *p = new DirtyPresetMessage();
    return p;
}

// From src/Messaging/0x007AC4E0_LoadPresetMessage_Create.cpp
// FUNCTION: 0x007AC4E0
Messages::Message *LoadPresetMessage::Create()
{
    return new LoadPresetMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadPresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadPresetMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void LoadPresetMessage::Read(Messages::DataStream *input)
{
    input->ReadInt32(&presetIndex);
    input->ReadInt32(&presetType);
}

// From src/Messaging/0x007AC560_SavePresetMessage_Create.cpp
// FUNCTION: 0x007AC560
Messages::Message *SavePresetMessage::Create()
{
    return new SavePresetMessage();
}

// From src/Messaging/0x007AC5E0_SetBehaviourMessage_Create.cpp
// FUNCTION: 0x007AC5E0
Messages::Message *SetBehaviourMessage::Create()
{
    return new SetBehaviourMessage();
}

// From src/Messaging/0x007AC660_RefreshTacticsDataMessage_Create.cpp
// FUNCTION: 0x007AC660
Messages::Message *RefreshTacticsDataMessage::Create()
{
    return new RefreshTacticsDataMessage();
}

// From src/Messaging/0x007AC6E0_ValidateActionMessage_Create.cpp
// FUNCTION: 0x007AC6E0
Messages::Message *ValidateActionMessage::Create()
{
    return new ValidateActionMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SavePresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SavePresetMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SavePresetMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&presetIndex);
}

// From src/Messaging/0x007AC760_DirtyPresetMessage_Clone.cpp
// FUNCTION: 0x007AC760
Messages::Message *DirtyPresetMessage::Clone()
{
    DirtyPresetMessage *p = new DirtyPresetMessage(*this);
    return p;
}

// From src/Messaging/0x007AC7D0_DirtyPresetMessage_GetName.cpp
// FUNCTION: 0x007AC7D0
ECBase::ECString *DirtyPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"DirtyPresetMessage");
    return &s_name;
}

// From src/Messaging/0x007AC840_LoadPresetMessage_Clone.cpp
// FUNCTION: 0x007AC840
Messages::Message *LoadPresetMessage::Clone()
{
    return new LoadPresetMessage(*this);
}

// From src/Messaging/0x007AC8B0_LoadPresetMessage_GetName.cpp
// FUNCTION: 0x007AC8B0
ECBase::ECString *LoadPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadPresetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetBehaviourMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetBehaviourMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetBehaviourMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetBehaviourMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&behaviour);
}

// From src/Messaging/0x007AC920_SavePresetMessage_Clone.cpp
// FUNCTION: 0x007AC920
Messages::Message *SavePresetMessage::Clone()
{
    return new SavePresetMessage(*this);
}

// From src/Messaging/0x007AC990_SavePresetMessage_GetName.cpp
// FUNCTION: 0x007AC990
ECBase::ECString *SavePresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SavePresetMessage");
    return &s_name;
}

// From src/Messaging/0x007ACA00_SetBehaviourMessage_Clone.cpp
// FUNCTION: 0x007ACA00
Messages::Message *SetBehaviourMessage::Clone()
{
    return new SetBehaviourMessage(*this);
}

// From src/Messaging/0x007ACA70_SetBehaviourMessage_GetName.cpp
// FUNCTION: 0x007ACA70
ECBase::ECString *SetBehaviourMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBehaviourMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshTacticsDataMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshTacticsDataMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RefreshTacticsDataMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&readItemTemplateFallback);
}

// From src/Messaging/0x007ACAE0_RefreshTacticsDataMessage_Clone.cpp
// FUNCTION: 0x007ACAE0
Messages::Message *RefreshTacticsDataMessage::Clone()
{
    return new RefreshTacticsDataMessage(*this);
}

// From src/Messaging/0x007ACB50_RefreshTacticsDataMessage_GetName.cpp
// FUNCTION: 0x007ACB50
ECBase::ECString *RefreshTacticsDataMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshTacticsDataMessage");
    return &s_name;
}

// From src/Messaging/0x007ACBC0_ValidateActionMessage_Clone.cpp
// FUNCTION: 0x007ACBC0
Messages::Message *ValidateActionMessage::Clone()
{
    return new ValidateActionMessage(*this);
}

// From src/Messaging/0x007ACC30_ValidateActionMessage_GetName.cpp
// FUNCTION: 0x007ACC30
ECBase::ECString *ValidateActionMessage::GetName()
{
    static ECBase::ECString s_name(L"ValidateActionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ValidateActionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ValidateActionMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ValidateActionMessage::Read(Messages::DataStream *stream)
{
    stream->ReadInt32(&data4);
}

// From src/AI/0x007ACCA0_PartyTacticEntry_PartyTacticEntry.cpp
// FUNCTION: 0x007ACCA0
PartyTacticEntry::~PartyTacticEntry()
{
}

// FUNCTION: 0x007ACDF0
void PartyTacticEntry::RefreshItem(bool readItemTemplateFallback)
{
    if (command.Get() == 7)
    {
        SmartData::Attribute<unsigned int> *cmdItem = &commandItem;
        if (cmdItem->Get() != 0xffffffffu)
        {
            CCItem *item = g_clientExoApp->GetItemById(cmdItem->Get());
            if (item != 0)
            {
                itemResRef = item->wsA;
                itemTag = item->tagText;
                ECBase::ECString *text = item->nameAttribute.GetValueAddress()->GetText();
                itemName.Set(*text);
                itemIcon.Set(item->iconName);
                commandParam.Set(item->abilityId.Get());
            }
            else
            {
                cmdItem->Set(0xffffffffu);
            }
        }
        else if (readItemTemplateFallback)
        {
            ECBase::ECString description;
            int abilityId;
            ItemTemplate::ReadDisplay(itemResRef, itemName.GetValueAddress(), itemIcon.GetValueAddress(), &description,
                                      &abilityId);
        }
    }
    else
    {
        commandItem.Set(0xffffffffu);
        itemName.Set(L"");
        itemIcon.Set(L"");
        itemResRef.Assign(L"");
        itemTag.Assign(L"");
    }
}

// FUNCTION: 0x007AD070
void PartyTactics::RefreshAllItems(bool readItemTemplateFallback)
{
    ECBase::ECDynArray<PartyTacticEntry *> *list = tacticsList.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        PartyTacticEntry *&entry = (*list)[i];
        entry->RefreshItem(readItemTemplateFallback);
    }
}

// FUNCTION: 0x007AD0D0
PartyTactics *PartyTactics::Of(unsigned int id)
{
    PartyTactics *result = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature)
        result = creature->tactics.Get();
    return result;
}

// FUNCTION: 0x007AD100
bool PartyTactics::HandleMessage(const DirtyPresetMessage &message)
{
    *dirty.GetValueAddress() = true;
    dirty.NotifyObservers();
    return true;
}

// FUNCTION: 0x007AD120
bool PartyTactics::HandleMessage(const SetBehaviourMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(ownerId);
    if (creature != 0)
    {
        creature->stats.Get()->SetBase(0x12, message.behaviour, 1);
        creature->stats.Get()->RefreshCreatureAttributes();
    }
    return true;
}

// FUNCTION: 0x007AD170
bool PartyTactics::HandleMessage(const RefreshTacticsDataMessage &message)
{
    const RefreshTacticsDataMessage *refresh = &message;
    RefreshAllItems(refresh->readItemTemplateFallback != 0);
    return true;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From src/AI/0x007AD310_PartyTacticEntry_PartyTacticEntry.cpp
// FUNCTION: 0x007AD310
PartyTacticEntry::PartyTacticEntry()
    : SmartData::SmartObject(), enabled(false), target(0), targetId(0u), condition(0), conditionId(0u), command(0),
      commandParam(0), commandItem(0xffffffffu), itemName(ECBase::ECString()), itemIcon(ECBase::ECString())
{
    AddNamedMember(L"Enabled", &enabled);
    AddNamedMember(L"Target", &target);
    AddNamedMember(L"TargetID", &targetId);
    AddNamedMember(L"Condition", &condition);
    AddNamedMember(L"ConditionID", &conditionId);
    AddNamedMember(L"Command", &command);
    AddNamedMember(L"CommandParam", &commandParam);
    AddNamedMember(L"CommandItem", &commandItem);
    AddNamedMember(L"ItemName", &itemName);
    AddNamedMember(L"ItemIcon", &itemIcon);
    enabled.Set(true);
}

// From src/AI/0x007AD880_PartyTacticEntry_WriteToSave.cpp
// FUNCTION: 0x007AD880
void PartyTacticEntry::WriteToSave(Gff4::BlockRef *blk)
{
    if (blk->block == 0)
        return;
    blk->SetUInt8(Gff4::FieldId::SavegameTacticEntryEnabled, enabled.Get());
    blk->SetUInt8(Gff4::FieldId::SavegameTacticEntryTarget, static_cast<unsigned char>(target.Get()));
    blk->SetUInt16(Gff4::FieldId::SavegameTacticEntryCondition, static_cast<unsigned short>(condition.Get()));
    blk->SetInt32(Gff4::FieldId::SavegameTacticEntryCommand, command.Get());
    blk->SetInt32(Gff4::FieldId::SavegameTacticEntryCommandParam, commandParam.Get());
    if (blk->HasField(Gff4::FieldId::SavegameTacticEntryCommandItemTag))
    {
        blk->SetStringById(Gff4::FieldId::SavegameTacticEntryCommandItemTag, &itemTag);
        blk->SetStringById(Gff4::FieldId::SavegameTacticEntryCommandItemResRef, &itemResRef);
    }
    blk->SetUInt32(Gff4::FieldId::SavegameTacticEntryTargetObjectID, targetId.Get());
    blk->SetUInt32(Gff4::FieldId::SavegameTacticEntryConditionObjectID, conditionId.Get());
}

// The original override leaves EAX unspecified on fallthrough.

// FUNCTION: 0x007AD9B0
void PartyTactics::WriteEntriesToSave(Gff4::BlockRef *saveBlock, ECBase::ECDynArray<PartyTacticEntry *> *entryVector)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    saveBlock->GetStructListField(&list, Gff4::FieldId::SavegameTacticsList);
    if (list.block != 0)
    {
        ECBase::ECDynArray<PartyTacticEntry *> &ev = *entryVector;
        unsigned int count = ev.InlineSize();
        list.ResizeList(count);
        for (unsigned int index = 0; index < count; ++index)
        {
            list.GetStructListElement(&elem, index);
            (ev[index])->WriteToSave(&elem);
        }
    }
}

// FUNCTION: 0x007ADA40
PartyTacticEntry *PartyTactics::GetEntryAt(unsigned int index)
{
    PartyTacticEntry *result = 0;
    if (index < tacticsList.GetValueAddress()->InlineSize())
        result = (*tacticsList.GetValueAddressForChange())[index];
    return result;
}

// FUNCTION: 0x007ADAB0
int PartyTactics::GetPresetId()
{
    int result = 0;
    do
    {
        if (presetType.Get() != 2)
            break;
        if (dirty.Get())
            break;
        if (presetIndex.Get() < 0)
            break;
        PresetIds *ids = presetIdList.GetValueAddress();
        int count = ids->size();
        if (presetIndex.Get() >= count)
            break;
        result = ids->GetAt(presetIndex.Get())->Get();
    } while (0);
    return result;
}

// FUNCTION: 0x007ADB40
void PartyTactics::SetPresetId(int presetId)
{
    int presetIndexFound = -1;
    unsigned int i = 0;
    PresetIds *ids = presetIdList.GetValueAddress();
    for (; i < ids->InlineSize(); ++i)
    {
        if (PresetIdAt(*ids, i).Get() == presetId)
        {
            presetIndexFound = i;
            break;
        }
    }
    if (presetIndexFound < 0)
    {
        return;
    }

    TacticArray *entries = tacticsList.GetValueAddress();
    for (unsigned int j = 0; j < entries->size(); ++j)
    {
        (*entries)[j]->Reset();
    }

    CScriptEvent *ev = new CScriptEvent();
    ev->creator = ownerId;
    ev->SetObject(0, ownerId);
    ev->SetInteger(0, presetId);
    ev->type = ScriptConst::EVENT_TYPE_LOAD_TACTICS_PRESET;
    g_clientExoApp->aiMaster->DeliverNow(ownerId, ownerId, 10, ev);

    *presetIndex.GetValueAddress() = presetIndexFound;
    *presetType.GetValueAddress() = 2;
    presetType.NotifyObservers();
    presetIndex.NotifyObservers();
    tacticsList.NotifyObservers();
}

// FUNCTION: 0x007ADCF0
PartyTacticEntry *PartyTactics::EntryOf(int id, int index)
{
    PartyTacticEntry *result = 0;
    PartyTactics *self = Of(id);
    if (self != 0)
    {
        result = self->GetEntryAt(index);
    }
    return result;
}

// FUNCTION: 0x007ADD20
void PartyTacticEntry::ReadFromSave(Gff4::BlockRef *block)
{
    if (block->block != 0)
    {
        enabled.Set(block->GetUInt8(Gff4::FieldId::SavegameTacticEntryEnabled, 0u) != 0);
        target.Set(block->GetUInt8(Gff4::FieldId::SavegameTacticEntryTarget, 0u));
        condition.Set(block->GetUInt16(Gff4::FieldId::SavegameTacticEntryCondition, 0));
        command.Set(block->GetRawDword(Gff4::FieldId::SavegameTacticEntryCommand, 0));
        commandParam.Set(block->GetRawDword(Gff4::FieldId::SavegameTacticEntryCommandParam, 0));
        if (block->HasField(Gff4::FieldId::SavegameTacticEntryCommandItemTag))
        {
            // GOG passes one zero word at 0x007ADE70 and 0x007ADEAA. GetStringById
            // would copy a full ECString from it if the second field were absent.
            itemTag = block->GetStringById(Gff4::FieldId::SavegameTacticEntryCommandItemTag,
                                           Gff4::ZeroWordDefault<ECBase::ECString>());
            itemResRef = block->GetStringById(Gff4::FieldId::SavegameTacticEntryCommandItemResRef,
                                              Gff4::ZeroWordDefault<ECBase::ECString>());
        }
        targetId.Set(block->GetRawDword(Gff4::FieldId::SavegameTacticEntryTargetObjectID, 0xffffffff));
        conditionId.Set(block->GetRawDword(Gff4::FieldId::SavegameTacticEntryConditionObjectID, 0xffffffff));
    }
}

// FUNCTION: 0x007ADF40
void PartyTactics::Save(Gff4::BlockRef *gffStruct)
{
    if (gffStruct->block)
    {
        Gff4::BlockRef tactics = gffStruct->GetStructField(Gff4::FieldId::SavegameTacticsTable);
        if (tactics.block)
        {
            unsigned char byteValue = enabled.Get();
            tactics.SetUInt8(Gff4::FieldId::SavegameTacticsEnabled, byteValue);
            if (tactics.HasField(Gff4::FieldId::SavegameTacticsDirty))
            {
                byteValue = dirty.Get();
                tactics.SetUInt8(Gff4::FieldId::SavegameTacticsDirty, byteValue);
                byteValue = presetType.Get();
                tactics.SetUInt8(Gff4::FieldId::SavegameTacticsPresetType, byteValue);
                byteValue = presetIndex.Get();
                tactics.SetUInt8(Gff4::FieldId::SavegameTacticsPresetIndex, byteValue);
                unsigned count, j;
                Gff4::BlockRef presetIds;
                tactics.GetStructFieldRef(&presetIds, Gff4::FieldId::SavegameTacticsPresetList);
                if (presetIds.block)
                {
                    PresetIds *pv = presetIdList.GetValueAddress();
                    count = pv->InlineSize();
                    presetIds.ResizeList(count);
                    j = 0;
                    if (j < count)
                    {
                        do
                        {
                            byteValue = static_cast<unsigned char>((*pv)[j].Get());
                            presetIds.SetListUInt8(j, byteValue);
                            ++j;
                        } while (j < count);
                    }
                }
                Gff4::BlockRef presets;
                tactics.GetStructListField(&presets, Gff4::FieldId::SavegameTacticsCustomList);
                if (presets.block)
                {
                    count = customPresets.InlineSize();
                    presets.ResizeList(count);
                    for (j = 0; j < count; j++)
                    {
                        Gff4::BlockRef preset;
                        presets.GetStructListElement(&preset, j);
                        if (preset.block)
                            WriteEntriesToSave(&preset, &customPresets[j]);
                    }
                }
            }
            WriteEntriesToSave(&tactics, tacticsList.GetValueAddress());
        }
    }
}

// FUNCTION: 0x007AE160
void PartyTactics::CopyEntryValues(TacticArray *destination, TacticArray *source)
{
    TacticArray *const &destEntries = destination;
    TacticArray *const &sourceEntries = source;
    unsigned int n = destEntries->InlineSize();
    if (n == sourceEntries->InlineSize())
    {
        for (unsigned i = 0; i < n; ++i)
        {
            (*destEntries)[i]->command = (*sourceEntries)[i]->command;
            (*destEntries)[i]->commandParam = (*sourceEntries)[i]->commandParam;
            (*destEntries)[i]->condition = (*sourceEntries)[i]->condition;
            (*destEntries)[i]->conditionId = (*sourceEntries)[i]->conditionId;
            (*destEntries)[i]->enabled = (*sourceEntries)[i]->enabled;
            (*destEntries)[i]->target = (*sourceEntries)[i]->target;
            (*destEntries)[i]->targetId = (*sourceEntries)[i]->targetId;
        }
    }
}

// FUNCTION: 0x007AE4B0
bool PartyTactics::HandleMessage(const LoadPresetMessage &message)
{
    *dirty.GetValueAddress() = false;
    if (message.presetType == 2)
    {
        *enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = message.presetIndex;
        if (index >= 0)
        {
            PresetIds *ids = presetIdList.GetValueAddress();
            int count = ids->InlineSize();
            if (index < count)
            {
                int presetId = ids->GetAt(index)->Get();
                if (presetId != 0)
                {
                    SetPresetId(presetId);
                    if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->tutorialControl != 0)
                    {
                        CCModule *m = g_clientExoApp->GetModule();
                        m->tutorialControl->SendEvent(ScriptConst::EVENT_TYPE_TRAINING_TACTIC_PRESET_SELECTED, 0);
                    }
                }
            }
        }
    }
    else if (message.presetType == 1)
    {
        *enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = message.presetIndex;
        if (index >= 0)
        {
            int count = customPresets.InlineSize();
            if (index < count)
            {
                TacticArray *src = customPresets.At(index);
                CopyEntryValues(tacticsList.GetValueAddress(), src);
                *presetIndex.GetValueAddress() = message.presetIndex;
                *presetType.GetValueAddress() = 1;
                presetType.NotifyObservers();
                presetIndex.NotifyObservers();
                tacticsList.NotifyObservers();
                if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->tutorialControl != 0)
                {
                    CCModule *m = g_clientExoApp->GetModule();
                    m->tutorialControl->SendEvent(ScriptConst::EVENT_TYPE_TRAINING_TACTIC_PRESET_SELECTED, 0);
                }
            }
        }
    }
    else
    {
        *enabled.GetValueAddress() = false;
        enabled.NotifyObservers();
        *presetIndex.GetValueAddress() = 0;
        *presetType.GetValueAddress() = 0;
        presetType.NotifyObservers();
        presetIndex.NotifyObservers();
        ECBase::ECDynArray<PartyTacticEntry *> *list = tacticsList.GetValueAddress();
        for (unsigned int i = 0; i < list->size(); ++i)
        {
            (*list)[i]->Reset();
            SmartData::Attribute<bool> &flag = (*list)[i]->enabled;
            flag.Set(false);
        }
        tacticsList.NotifyObservers();
    }
    dirty.NotifyObservers();
    return true;
}

// FUNCTION: 0x007AE780
bool PartyTactics::HandleMessage(const SavePresetMessage &message)
{
    int index = message.presetIndex;
    if (index >= 0)
    {
        if (index < static_cast<int>(customPresets.size()))
        {
            TacticArray *src = &customPresets[index];
            CopyEntryValues(src, tacticsList.GetValueAddress());
            *presetIndex.GetValueAddress() = message.presetIndex;
            *presetType.GetValueAddress() = 1;
            *dirty.GetValueAddress() = false;
            dirty.NotifyObservers();
            presetType.NotifyObservers();
            presetIndex.NotifyObservers();
        }
    }
    return true;
}

// FUNCTION: 0x007AE950 SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007AE9D0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry *> >::GetMemberName

// FUNCTION: 0x007AEA50 SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007AEA70 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> >::GetValue

// FUNCTION: 0x007AEAD0 SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// GOG passes the same 32-bit ID to the signed table reader and unsigned result vector.
static inline void ReadTacticRowId(C2DASource *table, int index, unsigned int &id)
{
    table->GetIntByRowIndex(index, 0x66fbc936, (int *)&id);
}

// FUNCTION: 0x007AEB50
bool PartyTactics::ListConditions(int conditionBase, int target, std::vector<unsigned int> *ids,
                                  std::vector<unsigned int> *objects)
{
    bool result = false;
    C2DASource *table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        const int count = table->vf14();
        int row = 0;
        if (count > 0)
            do
            {
                unsigned int rowId = 0;
                int followerAI;
                int baseCondition;
                bool generatePerFollower;
                bool showOnSelf;
                ReadTacticRowId(table, row, rowId);
                bool ok = table->GetIntByRowId(rowId, 0x2a1af533, &followerAI);
                ok = ok & table->GetIntByRowId(rowId, 0x56bb2ec7, &baseCondition);
                ok = ok & table->GetBoolByRowId(rowId, 0x1f36ea4e, &generatePerFollower);
                ok = ok & table->GetBoolByRowId(rowId, 0x0a7453a1, &showOnSelf);
                if (ok && followerAI != 0 && baseCondition == conditionBase && (showOnSelf == 1 || target != 1))
                {
                    if (generatePerFollower != 0)
                    {
                        for (int idx = 0; idx < party->GetPartyPoolCount(); ++idx)
                        {
                            unsigned int memberId = (*party->poolMembers.GetValueAddress())[idx];
                            unsigned int heroId = party->GetHero();
                            if (memberId != heroId)
                            {
                                result = true;
                                if (ids == 0)
                                {
                                    return true;
                                }
                                ids->push_back(rowId);
                                if (objects != 0)
                                {
                                    const unsigned int object = memberId;
                                    objects->push_back(object);
                                }
                            }
                        }
                    }
                    else
                    {
                        result = true;
                        if (ids == 0)
                        {
                            return true;
                        }
                        ids->push_back(rowId);
                        if (objects != 0)
                        {
                            objects->push_back(0xffffffffu);
                        }
                    }
                }
                ++row;
            } while (row < count);
    }
    return result;
}

// FUNCTION: 0x007AED50
bool __cdecl PartyTactics::ListAbilities(unsigned int creature, int target, int conditionBase,
                                         std::vector<unsigned int> *out)
{
    bool result = false;
    CCCreature *creatureObj = g_clientExoApp->GetCreatureById(creature);
    if (creatureObj != 0)
    {
        CCCreatureStats *stats = creatureObj->stats.Get();
        C2DASource *t1 = g_rules->gdaStore->FindTable(1);
        C2DASource *t2 = g_rules->gdaStore->FindTable(0x8b);
        if (stats != 0 && t1 != 0 && t2 != 0)
        {
            unsigned int targetBit = PartyTactics::TargetTypeToAbilityTargetBit(target);
            int cond = 0;
            if (conditionBase != 0)
            {
                t2->GetIntByRowId(conditionBase, 0x8a2e61df, &cond);
            }
            for (unsigned int idx = 1; idx <= 3; ++idx)
            {
                ECBase::ECDynArray<unsigned int> *vec = stats->GetAbilityVector(idx);
                for (unsigned int k = 0; k < vec->size(); ++k)
                {
                    unsigned int rowId = (*vec)[k];
                    int useType, targetType, aoeType, showInTactics;
                    bool b1 = t1->GetIntByRowId(rowId, 0xacefc4c2, &useType);
                    b1 &= t1->GetIntByRowId(rowId, 0xf642429, &targetType);
                    b1 &= t1->GetIntByRowId(rowId, 0x2eb7565c, &aoeType);
                    b1 &= t1->GetIntByRowId(rowId, 0x50a30845, &showInTactics);
                    bool hit = false;
                    bool all = b1;
                    if (all && useType == 4 && showInTactics != 0)
                    {
                        // TargetTypeToAbilityTargetBit returns 1, 2, or 4, so (targetBit & 7) != 0 is always true
                        // in the exe.
                        bool f = (targetBit & 7) != 0;
                        if (cond == 0)
                        {
                            hit = f || targetType == 1;
                        }
                        else
                        {
                            hit = f && aoeType != 0;
                        }
                    }
                    if (hit)
                    {
                        result = true;
                        if (out == 0)
                        {
                            return true;
                        }
                        unsigned int tmp = rowId;
                        out->push_back(tmp);
                    }
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x007AEF50
bool PartyTactics::ListModalAbilities(unsigned int creature, std::vector<unsigned int> *out)
{
    bool result = false;
    unsigned int idx;
    CCCreature *obj = g_clientExoApp->GetCreatureById(creature);
    if (obj != 0)
    {
        CCCreatureStats *stats = obj->stats.Get();
        C2DASource *table = g_rules->gdaStore->FindTable(1);
        if (stats != 0 && table != 0)
        {
            for (unsigned int slot = 1; slot <= 3; ++slot)
            {
                ECBase::ECDynArray<unsigned int> *v = stats->GetAbilityVector(slot);
                for (idx = 0; idx < v->size(); ++idx)
                {
                    unsigned int rowId = (*v)[idx];
                    int c;
                    int d;
                    bool ok1 = table->GetIntByRowId(rowId, 0xacefc4c2, &c);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &d);
                    if ((ok1 & ok2) && c == 2 && d != 0)
                    {
                        result = true;
                        if (out == 0)
                        {
                            return true;
                        }
                        unsigned int copy = rowId;
                        out->push_back(copy);
                    }
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x007AF0A0 ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Resize

// FUNCTION: 0x007AF0E0 SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/AI/0x007AF190_PartyTacticEntry_DefineSaveStruct.cpp
// FUNCTION: 0x007AF190
unsigned int PartyTacticEntry::DefineSaveStruct(Gff4::RootedFile *file)
{
    Gff4::Template entry(0x31455450);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryEnabled, Gff4::kFieldTypeUint8);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryTarget, Gff4::kFieldTypeUint8);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryCondition, Gff4::kFieldTypeUint16);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryCommand, Gff4::kFieldTypeSint32);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryCommandParam, Gff4::kFieldTypeSint32);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryCommandItemTag, Gff4::kFieldTypeString);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryCommandItemResRef, Gff4::kFieldTypeString);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryTargetObjectID, Gff4::kFieldTypeUint32);
    AddField(entry, Gff4::FieldId::SavegameTacticEntryConditionObjectID, Gff4::kFieldTypeUint32);
    return file->AddTemplate(&entry);
}

// FUNCTION: 0x007AF2E0
void PartyTactics::ResizeEntries(ECBase::ECDynArray<PartyTacticEntry *> *entries, unsigned n)
{
    unsigned old = entries->InlineSize();
    for (unsigned i = n; i < old; ++i)
    {
        if ((*entries)[i])
        {
            delete (*entries)[i];
            (*entries)[i] = 0;
        }
    }
    entries->Resize(n);
    for (unsigned j = old; j < n; ++j)
    {
        (*entries)[j] = new PartyTacticEntry;
    }
}

// FUNCTION: 0x007AF420
void PartyTactics::ReadEntriesFromSave(Gff4::BlockRef *saveBlock, ECBase::ECDynArray<PartyTacticEntry *> *entryVector)
{
    Gff4::BlockRef entry;
    Gff4::BlockRef list;
    Gff4::BlockRef elem;

    saveBlock->GetStructListField(&list, Gff4::FieldId::SavegameTacticsList);
    if (list.block != 0)
    {
        entry.block = 0;
        entry.blockOffset = 0;
        entry.offset = 0;
        unsigned int n = list.GetListCount();
        ResizeEntries(entryVector, n);
        for (unsigned int index = 0; index < n; ++index)
        {
            entry = *list.GetStructListElement(&elem, index);
            if (entry.block != 0)
            {
                (*entryVector)[index]->ReadFromSave(&entry);
            }
        }
    }
}

// FUNCTION: 0x007AF4E0
void PartyTactics::AddPresetId(int presetId)
{
    SmartData::Attribute<int> attribute(presetId);
    PresetIds *ids = presetIdList.GetValueAddress();
    if (ids->IndexOf(attribute) == -1)
    {
        ids->push_back(attribute);
    }
}

// FUNCTION: 0x007AF570
bool PartyTactics::ListBaseConditions(int target, std::vector<unsigned int> *out)
{
    bool result = false;
    C2DASource *conditions = g_rules->gdaStore->FindTable(0x8b);
    C2DASource *targets = g_rules->gdaStore->FindTable(0x8c);
    if (conditions != 0 && targets != 0)
    {
        int baseMask = 0;
        if (targets->GetIntByRowId(target, 0x12a02374, &baseMask) && baseMask != 0)
        {
            int count = conditions->vf14();
            for (int i = 0; i < count; ++i)
            {
                unsigned int rowId = 0;
                ReadTacticRowId(conditions, i, rowId);
                int followerAI;
                int validForTarget;
                bool readFollowerAI = conditions->GetIntByRowId(rowId, 0x2a1af533, &followerAI);
                bool readTargetMask = conditions->GetIntByRowId(rowId, 0x77485db5, &validForTarget);
                if ((readFollowerAI & readTargetMask) && followerAI != 0 && (baseMask & validForTarget) != 0 &&
                    PartyTactics::ListConditions(rowId, target, 0, 0))
                {
                    result = true;
                    if (out == 0)
                    {
                        return true;
                    }
                    out->push_back(rowId);
                }
            }
        }
    }
    return result;
}

// When out == 0, returns true if any usable item matches target; when out != 0,
// appends matching item object IDs to out and always returns false.
// FUNCTION: 0x007AF6C0
bool __cdecl PartyTactics::ListItems(int target, ECBase::ECDynArray<int> *out)
{
    C2DASource *table = g_rules->gdaStore->FindTable(1);
    unsigned int index = 0;
    if (table)
    {
        unsigned int bit = PartyTactics::TargetTypeToAbilityTargetBit(target);
        ECBase::ECDynArray<CCItem *> items(0);
        CCParty *party = g_clientExoApp->GetParty();
        party->inventory->AppendItemsTo(&items);
        for (; index < items.InlineSize(); ++index)
        {
            if (items[index] != 0)
            {
                CCItem *item = items[index];
                int rowId = item->abilityId.Get();
                if (rowId != 0)
                {
                    int col1;
                    int col2;
                    bool ok1 = table->GetIntByRowId(rowId, 0xf642429, &col1);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &col2);
                    if ((ok1 & ok2) && col2 != 0 && (col1 & bit) != 0)
                    {
                        if (out == 0)
                        {
                            return true;
                        }
                        CCItem &current = **items.At(index);
                        const unsigned int &id = current.CGameObject_data.Get();
                        out->push_back(id);
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x007AF850
void PartyTactics::DefineSaveStructs(Gff4::Template *builder, Gff4::RootedFile *file)
{
    unsigned int entryType = PartyTacticEntry::DefineSaveStruct(file);
    Gff4::Template preset(0x314c5450);
    AddField(preset, Gff4::FieldId::SavegameTacticsList, entryType | 0xc0000000);
    unsigned int presetTypeId = file->AddTemplate(&preset);
    Gff4::Template tactics(0x31545450);
    AddField(tactics, Gff4::FieldId::SavegameTacticsList, entryType | 0xc0000000);
    AddField(tactics, Gff4::FieldId::SavegameTacticsEnabled, Gff4::kFieldTypeUint8);
    AddField(tactics, Gff4::FieldId::SavegameTacticsDirty, Gff4::kFieldTypeUint8);
    AddField(tactics, Gff4::FieldId::SavegameTacticsPresetType, Gff4::kFieldTypeUint8);
    AddField(tactics, Gff4::FieldId::SavegameTacticsPresetIndex, Gff4::kFieldTypeUint8);
    AddField(tactics, Gff4::FieldId::SavegameTacticsPresetList, 0x80000000);
    AddField(tactics, Gff4::FieldId::SavegameTacticsCustomList, presetTypeId | 0xc0000000);
    AddField(*builder, Gff4::FieldId::SavegameTacticsTable, file->AddTemplate(&tactics) | 0x40000000);
}

// FUNCTION: 0x007AFB70
void PartyTactics::SetNumTactics(unsigned count)
{
    unsigned n = count;
    ResizeEntries(tacticsList.GetValueAddress(), n);
    unsigned i = 0;
    while (i < customPresets.InlineSize())
    {
        ResizeEntries(&customPresets[i], n);
        ++i;
    }
}

// FUNCTION: 0x007AFBF0
void PartyTactics::Load(Gff4::BlockRef *root)
{
    if (root->block != 0)
    {
        Gff4::BlockRef tactics = root->GetStructField(Gff4::FieldId::SavegameTacticsTable);
        if (tactics.block != 0)
        {
            {
                int zero = 0;
                enabled.Set(tactics.GetUInt8(Gff4::FieldId::SavegameTacticsEnabled, zero) != 0);
            }
            if (tactics.HasField(Gff4::FieldId::SavegameTacticsDirty))
            {
                dirty.Set(tactics.GetUInt8(Gff4::FieldId::SavegameTacticsDirty, dirty.Get()) != 0);
                presetType.Set(tactics.GetUInt8(Gff4::FieldId::SavegameTacticsPresetType,
                                                static_cast<unsigned char>(presetType.Get())));
                presetIndex.Set(tactics.GetUInt8(Gff4::FieldId::SavegameTacticsPresetIndex,
                                                 static_cast<unsigned char>(presetIndex.Get())));

                Gff4::BlockRef presetIds;
                tactics.GetStructFieldRef(&presetIds, Gff4::FieldId::SavegameTacticsPresetList);
                if (presetIds.block != 0)
                {
                    unsigned int count = presetIds.GetListCount();
                    PresetIds *ids = presetIdList.GetValueAddress();
                    ids->Resize(count);
                    unsigned int i = 0;
                    if (count > 0)
                    {
                        do
                        {
                            (*ids)[i].Set(presetIds.GetListElementByte(i));
                        } while (++i < count);
                    }
                }

                Gff4::BlockRef presets;
                tactics.GetStructListField(&presets, Gff4::FieldId::SavegameTacticsCustomList);
                if (presets.block != 0)
                {
                    unsigned int cnt = customPresets.InlineSize();
                    unsigned int lc = presets.GetListCount();
                    if (cnt < lc)
                    {
                        cnt = customPresets.InlineSize();
                    }
                    else
                    {
                        cnt = presets.GetListCount();
                    }
                    unsigned int k = 0;
                    if (cnt > 0)
                    {
                        do
                        {

                            Gff4::BlockRef preset;
                            presets.GetStructListElement(&preset, k);
                            if (preset.block != 0)
                            {
                                ReadEntriesFromSave(&preset, &customPresets[k]);
                            }
                        } while (++k < cnt);
                    }
                }
            }
            ReadEntriesFromSave(&tactics, tacticsList.GetValueAddress());
        }
    }
}

// FUNCTION: 0x007AFE80
bool PartyTactics::ListCommands(unsigned int creature, int target, int conditionBase, std::vector<unsigned int> *out)
{
    bool found = false;
    C2DASource *commands = g_rules->gdaStore->FindTable(0x8d);
    C2DASource *targets = g_rules->gdaStore->FindTable(0x8c);
    if (commands != 0 && targets != 0)
    {
        int targetBaseTypeMask = 0;
        if (targets->GetIntByRowId(target, 0x12a02374, &targetBaseTypeMask) && targetBaseTypeMask != 0)
        {
            int count = commands->vf14();
            for (int i = 0; i < count; ++i)
            {
                unsigned int rowId = 0;
                ReadTacticRowId(commands, i, rowId);
                int followerAI;
                int validForTarget;
                int useType;
                int useItem;
                bool readFields = commands->GetIntByRowId(rowId, 0x2a1af533, &followerAI);
                readFields = readFields & commands->GetIntByRowId(rowId, 0x77485db5, &validForTarget);
                readFields = readFields & commands->GetIntByRowId(rowId, 0xacefc4c2, &useType);
                bool readUseItem = commands->GetIntByRowId(rowId, 0x58d1de43, &useItem);
                if ((readFields & readUseItem) && followerAI != 0 && (targetBaseTypeMask & validForTarget) != 0)
                {
                    bool valid = useType == 0;
                    if (!valid)
                    {
                        if (useType == 4)
                        {
                            if (useItem == 0)
                            {
                                valid = ListAbilities(creature, target, conditionBase, 0);
                            }
                            else
                            {
                                valid = ListItems(target, 0);
                            }
                        }
                        else
                        {
                            if (useType != 2)
                            {
                                continue;
                            }
                            valid = ListModalAbilities(creature, 0);
                        }
                    }
                    if (valid)
                    {
                        found = true;
                        if (out == 0)
                        {
                            return true;
                        }
                        out->push_back(rowId);
                    }
                }
            }
        }
    }
    return found;
}

// FUNCTION: 0x007B0040
bool __cdecl PartyTactics::IsCommandValid(unsigned int creature, int target, int conditionBase, unsigned int command,
                                          unsigned int param, unsigned int item)
{
    bool result = false;
    ECBase::ECDynArray<unsigned int> commands(0);
    ListCommands(creature, target, conditionBase, &commands);
    if (commands.VectorContains(command))
    {
        result = true;
    }
    else if (command == 4)
    {
        ECBase::ECDynArray<unsigned int> abilities(0);
        ListAbilities(creature, target, conditionBase, &abilities);
        if (abilities.VectorContains(param))
        {
            result = true;
        }
    }
    else if (command == 7 && item != 0xffffffff)
    {
        ECBase::ECDynArray<int> items(0);
        ListItems(target, &items);
        int ability = param;
        if (items.VectorContains(ability))
        {
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x007B0170
bool PartyTactics::HandleMessage(const ValidateActionMessage &message)
{
    TacticArray &entries = *tacticsList.GetValueAddress();
    int baseCondition = 0;
    int conditionId = entries[message.data4]->condition.Get();
    C2DASource *table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0)
    {
        table->GetIntByRowId(conditionId, 0x56bb2ec7, &baseCondition);
    }
    if (!PartyTactics::IsCommandValid(ownerId, entries[message.data4]->target.Get(), baseCondition,
                                      entries[message.data4]->command.Get(), entries[message.data4]->commandParam.Get(),
                                      entries[message.data4]->commandItem.Get()))
    {
        entries[message.data4]->command.Set(0);
        entries[message.data4]->commandParam.Set(0);
        entries[message.data4]->commandItem.Set(-1);
    }
    return true;
}

// FUNCTION: 0x007B0390 MessageFactoryRegistry::RegisterText<DirtyPresetMessage>

// FUNCTION: 0x007B0450 MessageFactoryRegistry::RegisterText<LoadPresetMessage>

// FUNCTION: 0x007B0510 MessageFactoryRegistry::RegisterText<SavePresetMessage>

// FUNCTION: 0x007B05D0 MessageFactoryRegistry::RegisterText<SetBehaviourMessage>

// FUNCTION: 0x007B0690 MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>

// FUNCTION: 0x007B0750 MessageFactoryRegistry::RegisterText<ValidateActionMessage>

// FUNCTION: 0x007B08D0
PartyTactics::~PartyTactics()
{
    SetNumTactics(0);
}

// FUNCTION: 0x007B09C0
inline Messages::ClassInfo *PartyTactics::GetClassInfo()
{
    return (StaticClassInfo());
}

// FUNCTION: 0x007B0A00 SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007B0A80
bool __cdecl PartyTactics::ListTargets(unsigned int creature, std::vector<unsigned int> *ids,
                                       std::vector<unsigned int> *objects)
{
    bool found = false;
    C2DASource *table = g_rules->gdaStore->FindTable(0x8c);
    if (table != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        const unsigned int hero = party->GetHero();
        const int count = table->vf14();
        for (int i = 0; i < count; ++i)
        {
            unsigned int rowId = 0;
            int active;
            bool perMember;
            ReadTacticRowId(table, i, rowId);
            bool hasActive = table->GetIntByRowId(rowId, 0x2a1af533, &active);
            bool hasPerMember = table->GetBoolByRowId(rowId, 0x1f36ea4e, &perMember);
            if ((hasActive & hasPerMember) && active != 0)
            {
                if (perMember != 0)
                {
                    int memberIndex = 0;
                    if (memberIndex < party->GetPartyPoolCount())
                    {
                        ECBase::ECDynArray<unsigned int> &pool = *party->poolMembers.GetValueAddress();
                        do
                        {
                            unsigned int memberId = pool[memberIndex];
                            if (memberId != hero && memberId != creature &&
                                PartyTactics::ListCommands(creature, rowId, 0, 0))
                            {
                                found = true;
                                if (ids == 0)
                                {
                                    return true;
                                }
                                ids->push_back(rowId);
                                if (objects != 0)
                                {
                                    const unsigned int objectId = memberId;
                                    objects->push_back(objectId);
                                }
                            }
                            ++memberIndex;
                        } while (memberIndex < party->GetPartyPoolCount());
                    }
                }
                else
                {
                    if ((creature != hero || rowId != 5) && PartyTactics::ListCommands(creature, rowId, 0, 0))
                    {
                        found = true;
                        if (ids == 0)
                        {
                            return true;
                        }
                        ids->push_back(rowId);
                        if (objects != 0)
                        {
                            objects->push_back(0xffffffff);
                        }
                    }
                }
            }
        }
    }
    return found;
}

// FUNCTION: 0x007AD190 MessageRegistry::RegisterHandler<PartyTactics,DirtyPresetMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007AD210 MessageRegistry::RegisterHandler<PartyTactics,SetBehaviourMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007AD290 MessageRegistry::RegisterHandler<PartyTactics,RefreshTacticsDataMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007AE850 MessageRegistry::RegisterHandler<PartyTactics,LoadPresetMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007AE8D0 MessageRegistry::RegisterHandler<PartyTactics,SavePresetMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007B0810 MessageRegistry::RegisterHandler<PartyTactics,ValidateActionMessage,{PartyTactics::HandleMessage,0}>

// FUNCTION: 0x007B0D20
void PartyTactics::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<PartyTactics, LoadPresetMessage, &PartyTactics::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<PartyTactics, SavePresetMessage, &PartyTactics::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<PartyTactics, DirtyPresetMessage, &PartyTactics::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<PartyTactics, SetBehaviourMessage, &PartyTactics::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<PartyTactics, RefreshTacticsDataMessage, &PartyTactics::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<PartyTactics, ValidateActionMessage, &PartyTactics::HandleMessage>();
}

// FUNCTION: 0x007B0EC0
void PartyTactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        PartyTactics::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007B0F10 ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry *> >::ECDynArray(const ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry *> > &)

// FUNCTION: 0x007B0F70
PartyTactics::PartyTactics(const PartyTactics &other)
    : SmartData::SmartObject(other), ownerId(other.ownerId), enabled(other.enabled), tacticsList(other.tacticsList),
      presetIdList(other.presetIdList), customPresets(other.customPresets), numCustomSlots(other.numCustomSlots),
      presetIndex(other.presetIndex), presetType(other.presetType), dirty(other.dirty)
{
}

// FUNCTION: 0x007B1080
SmartData::SmartObject *PartyTactics::Clone()
{
    return new PartyTactics(*this);
}

// FUNCTION: 0x007B1120
PartyTactics::PartyTactics(unsigned int ownerId)
    : ownerId(ownerId), enabled(true), tacticsList(TacticArray(0)), presetIdList(PresetIds(0)), customPresets(0),
      numCustomSlots(3), presetIndex(0), presetType(1), dirty(false)
{
    MessageFactoryRegistry::Get()->RegisterText<DirtyPresetMessage>(L"DirtyPresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<LoadPresetMessage>(L"LoadPresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<SavePresetMessage>(L"SavePresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetBehaviourMessage>(L"SetBehaviourMessage");
    MessageFactoryRegistry::Get()->RegisterText<RefreshTacticsDataMessage>(L"RefreshTacticsDataMessage");
    MessageFactoryRegistry::Get()->RegisterText<ValidateActionMessage>(L"ValidateActionMessage");
    AddNamedMember(L"Enabled", &enabled);
    AddNamedMember(L"TacticsList", &tacticsList);
    AddNamedMember(L"PresetIdList", &presetIdList);
    AddNamedMember(L"NumCustomSlots", &numCustomSlots);
    AddNamedMember(L"PresetIndex", &presetIndex);
    AddNamedMember(L"PresetType", &presetType);
    AddNamedMember(L"Dirty", &dirty);
    customPresets.resize(numCustomSlots.Get());
    SetNumTactics(4);
}

// FUNCTION: 0x00AD8610 `DirtyPresetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8620 `LoadPresetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8630 `SavePresetMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8640 `SetBehaviourMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8650 `RefreshTacticsDataMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD8660 `ValidateActionMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
