// The original translation unit of the object 0x007ACCA0..0x007AD9B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define DAO_GFF4_GETSTRINGBYID_NOALIAS
// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "PartyTacticEntry.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#undef GetClassInfo
#undef RegisterClass
#define HasMember(args)                                                                                                \
    HasMember(args);                                                                                                   \
    static const int hasMemberPureSpecifier
#define GetMemberId(args)                                                                                              \
    GetMemberId(args);                                                                                                 \
    static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Gff4/BlockRef.h"
#include <string.h>
#include <vector>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

namespace
{
// An expression temporary avoids VC8 treating a named string as a GS buffer.
// Inline the derived constructor so SetValue uses the temporary address rather
// than the base constructor return value, as in the original call sequence.
struct EmptyString : ECBase::ECString
{
    __forceinline EmptyString() : ECBase::ECString(L"")
    {
    }
};

} // namespace

__forceinline void AddSaveField(Gff4::Template &local, unsigned int id, unsigned int value)
{
    local.AddField(id, Gff4::FieldType(value));
}

#include "ECBase/ECDynArray.h"

template <> inline ECBase::ECDynArray<int>::~ECDynArray()
{
}

// ListItems 0x007AF6C0's item array destructs through the vector's out-of-line
// _Tidy (folded with the pointer vectors').
class CCItem;

#include "ChunkPool.h"
#include "PartyTactics.h"
#include "CCParty.h"
#include "CCItem.h"
#include "Inventory.h"
#include "CResRef.h"
#include "ItemTemplate.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "dao_vc8_intrin.h"
#include "CDataArrays.h"
#include "SavePresetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CRules.h"
#include "C2DASource.h"
#include "SaveEntry.h"
#include "GdaStore.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
#include "DirtyPresetMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "SetBehaviourMessage.h"
#include "LoadPresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECDynArrayOps.h"

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PresetIds;

#pragma intrinsic(_ReadWriteBarrier)

template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned>, ObjectIDArrayMemberLookup>::GetValueAddress()
{
    return &value;
}

typedef SmartData::Attribute<int> IntAttr;

typedef ECBase::ECDynArray<PartyTacticEntry *> TacticArray;

template __declspec(noinline) void std::vector<PartyTacticEntry *>::resize(unsigned);

#pragma intrinsic(_ReadBarrier)

template __declspec(noinline) std::vector<PartyTacticEntry *>::size_type std::vector<PartyTacticEntry *>::size() const;

static __forceinline IntAttr &PresetIdAt(ECBase::ECDynArray<IntAttr> &ids, unsigned int i)
{
    IntAttr *first = ids.RawFirst();
    _ReadBarrier();
    if (i < (first ? static_cast<unsigned>(ids.RawLast() - first) : 0))
        return first[i];
    return ECBase::ECDynArray<IntAttr>::s_default;
}

extern CClientExoApp *g_clientExoApp;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage, &PartyTactics::HandleMessage>
    SavePresetMessageHandler;

template <> inline SavePresetMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_SavePresetMessage);
}

extern CRules *g_rules;

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

static __forceinline void Add(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

static __forceinline PartyTacticEntry **ElementAt(void *list, unsigned int idx)
{
    return &(*(ECBase::ECDynArray<PartyTacticEntry *> *)list)[idx];
}

template __declspec(noinline) void std::vector<TacticArray>::resize(unsigned int);

template __declspec(noinline) std::vector<TacticArray>::vector(const std::vector<TacticArray> &);

template <> __forceinline ECBase::ECDynArray<TacticArray>::ECDynArray(unsigned count) : std::vector<TacticArray>(count)
{
}

template <>
__forceinline ECBase::ECDynArray<TacticArray>::ECDynArray(const ECBase::ECDynArray<TacticArray> &other)
    : std::vector<TacticArray>(other)
{
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, DirtyPresetMessage, &PartyTactics::HandleMessage>
    DirtyPresetMessageHandler;

template <> inline DirtyPresetMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_DirtyPresetMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, RefreshTacticsDataMessage,
                                                        &PartyTactics::HandleMessage>
    RefreshTacticsDataMessageHandler;

template <> inline RefreshTacticsDataMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_RefreshTacticsDataMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, ValidateActionMessage,
                                                        &PartyTactics::HandleMessage>
    ValidateActionMessageHandler;

template <> inline ValidateActionMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_ValidateActionMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SetBehaviourMessage, &PartyTactics::HandleMessage>
    SetBehaviourMessageHandler;

template <> inline SetBehaviourMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_SetBehaviourMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, LoadPresetMessage, &PartyTactics::HandleMessage>
    LoadPresetMessageHandler;

template <> inline LoadPresetMessageHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&PartyTactics::HandleMessage_LoadPresetMessage);
}

static __forceinline void RegisterNamedAttribute(PartyTactics &tactics, const ECBase::ECString &name,
                                                 SmartData::IAttribute *attribute, unsigned int &memberId)
{
    memberId = Crc32Wide(name.c_str(), name.size());
    tactics.AddMember(memberId, attribute);
    tactics.SetMemberName(const_cast<ECBase::ECString *>(&name), memberId);
}

// From src/AI/0x007ACCA0_PartyTacticEntry_PartyTacticEntry.cpp
// FUNCTION: 0x007ACCA0
PartyTacticEntry::~PartyTacticEntry()
{
}

// FUNCTION: 0x007ACDF0
void PartyTacticEntry::RefreshItem(bool flag)
{
    if (command.Get() == 7)
    {
        SmartData::Attribute<unsigned int> *cmdItem = &commandItem;
        if (cmdItem->Get() != (unsigned int)-1)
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
                cmdItem->Set((unsigned int)-1);
            }
        }
        else if (flag)
        {
            ECBase::ECString description;
            int abilityId;
            ItemTemplate::ReadDisplay(itemResRef, itemName.GetValueAddress(), itemIcon.GetValueAddress(), &description,
                                      &abilityId);
        }
    }
    else
    {
        commandItem.Set((unsigned int)-1);
        itemName.Set(L"");
        itemIcon.Set(L"");
        itemResRef.Assign(L"");
        itemTag.Assign(L"");
    }
}

// FUNCTION: 0x007AD070
void PartyTactics::RefreshAllItems(bool flag)
{
    ECBase::ECDynArray<PartyTacticEntry *> *list = tacticsList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0)
    {
        do
        {
            PartyTacticEntry **pp = &(*list)[i];
            (*pp)->RefreshItem(flag);
            ++i;
        } while (i < list->size());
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
bool PartyTactics::HandleMessage_DirtyPresetMessage(void *message)
{
    *dirty.GetValueAddress() = true;
    dirty.NotifyObservers();
    return true;
}

// FUNCTION: 0x007AD120
bool PartyTactics::HandleMessage_SetBehaviourMessage(void *message)
{
    int *msg = (int *)message;
    CCCreature *creature = g_clientExoApp->GetCreatureById(ownerId);
    if (creature != 0)
    {
        creature->stats.Get()->SetBase(0x12, (float)msg[1], 1);
        creature->stats.Get()->RefreshCreatureAttributes();
    }
    return true;
}

// FUNCTION: 0x007AD170
bool PartyTactics::HandleMessage_RefreshTacticsDataMessage(void *message)
{
    const RefreshTacticsDataMessage *refresh = static_cast<const RefreshTacticsDataMessage *>(message);
    RefreshAllItems(refresh->readItemTemplateFallback != 0);
    return true;
}

// FUNCTION: 0x007AD190
void PartyTactics::RegisterHandler_DirtyPresetMessage()
{
    DirtyPresetMessageHandler *h = new DirtyPresetMessageHandler;
    if ((DirtyPresetMessage::GetType::s_guard & 1) == 0)
    {
        DirtyPresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DirtyPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DirtyPresetMessage::s_classInfo, h);
}

// FUNCTION: 0x007AD210
void PartyTactics::RegisterHandler_SetBehaviourMessage()
{
    SetBehaviourMessageHandler *h = new SetBehaviourMessageHandler;
    if ((SetBehaviourMessage::GetType::s_guard & 1) == 0)
    {
        SetBehaviourMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetBehaviourMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(PartyTactics::StaticClassInfo(), &SetBehaviourMessage::s_classInfo, h);
}

// FUNCTION: 0x007AD290
void PartyTactics::RegisterHandler_RefreshTacticsDataMessage()
{
    RefreshTacticsDataMessageHandler *h = new RefreshTacticsDataMessageHandler;
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0)
    {
        RefreshTacticsDataMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshTacticsDataMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &RefreshTacticsDataMessage::s_classInfo, h);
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
void PartyTacticEntry::WriteToSave(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    if (*(int *)saveStruct == 0)
        return;
    *(unsigned char *)&saveStruct = enabled.Get();
    blk->SetUInt8(0x41b9, &saveStruct);
    *(unsigned char *)&saveStruct = (unsigned char)target.Get();
    blk->SetUInt8(0x41ba, &saveStruct);
    saveStruct = (void *)(unsigned short)condition.Get();
    blk->SetUInt16(0x41bb, (unsigned short *)&saveStruct);
    saveStruct = (void *)command.Get();
    blk->SetInt32(0x41bc, &saveStruct);
    saveStruct = (void *)commandParam.Get();
    blk->SetInt32(0x41bd, &saveStruct);
    if (blk->HasField(0x41c5))
    {
        blk->SetStringById(0x41c5, &itemTag);
        blk->SetStringById(0x41c6, &itemResRef);
    }
    saveStruct = (void *)targetId.Get();
    blk->SetUInt32(0x41b2, &saveStruct);
    saveStruct = (void *)conditionId.Get();
    blk->SetUInt32(0x41b3, &saveStruct);
}
