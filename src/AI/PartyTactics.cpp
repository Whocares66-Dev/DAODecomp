#include "ECBase/ECDynArray.h"

// The validation arrays inline destruction through the VC8 vector's out-of-line
// _Tidy.
template <> void std::vector<int>::_Tidy() throw();
template <> inline ECBase::ECDynArray<int>::~ECDynArray()
{
}

// ListItems 0x007AF6C0's item array destructs through the vector's out-of-line
// _Tidy (folded with the pointer vectors').
class CCItem;
template <> void std::vector<CCItem *>::_Tidy() throw();
template <> inline ECBase::ECDynArray<CCItem *>::~ECDynArray()
{
}

#include "ChunkPool.h"

template <> void std::vector<unsigned int>::_Tidy() throw();
template <> inline std::vector<unsigned int>::~vector() throw()
{
    _Tidy();
}
template <> inline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}

#include "PartyTactics.h"
#include "CCParty.h"
#include "CCItem.h"
#include "Inventory.h"
#include "CResRef.h"
#include "ItemTemplate.h"
#include "PartyTacticEntry.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "SmartData/Attribute.h"
#include "dao_vc8_intrin.h"
#include "SmartData/IAttribute.h"
#include "CDataArrays.h"
#include <vector>
#include "SavePresetMessage.h"
#include "Stub.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CRules.h"
#include "C2DASource.h"
#include "SaveEntry.h"
#include "Gff4/BlockRef.h"
#include "GdaStore.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "DirtyPresetMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"

#include "CCModule.h"
#include "TutorialControl.h"
#include "SetBehaviourMessage.h"
#include "LoadPresetMessage.h"
#include "Messages/MessageFactoryRegistry.h"

Messages::ClassInfo PartyTactics::s_classInfo = {-1, 0};

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PresetIds;

template <> void std::vector<SmartData::Attribute<int> >::push_back(const SmartData::Attribute<int> &);

#pragma intrinsic(_ReadWriteBarrier)

template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned>, ObjectIDArrayMemberLookup>::GetValueAddress()
{
    return &value;
}

typedef SmartData::Attribute<int> IntAttr;
typedef ECBase::ECDynArray<PartyTacticEntry *> TacticArray;

template <> void std::vector<PartyTacticEntry *>::resize(unsigned);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);

#pragma intrinsic(_ReadBarrier)

template <> std::vector<PartyTacticEntry *>::size_type std::vector<PartyTacticEntry *>::size() const;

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
    typedef bool (PartyTactics::*Callback)(void *message);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_SavePresetMessage;
}

extern CRules *g_rules;

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

static __forceinline void Add(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

static __forceinline PartyTacticEntry **ElementAt(void *list, unsigned int idx)
{
    return &(*(ECBase::ECDynArray<PartyTacticEntry *> *)list)[idx];
}

template <> void std::vector<ECBase::ECDynArray<PartyTacticEntry *> >::_Tidy() throw();
template <> std::vector<TacticArray>::vector(unsigned int);
template <> void std::vector<TacticArray>::resize(unsigned int);
template <> std::vector<TacticArray>::vector(const std::vector<TacticArray> &);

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
    typedef bool (PartyTactics::*Callback)(void *message);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_DirtyPresetMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, RefreshTacticsDataMessage,
                                                        &PartyTactics::HandleMessage>
    RefreshTacticsDataMessageHandler;
template <> inline RefreshTacticsDataMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void *message);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_RefreshTacticsDataMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, ValidateActionMessage,
                                                        &PartyTactics::HandleMessage>
    ValidateActionMessageHandler;
template <> inline ValidateActionMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void *message);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_ValidateActionMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SetBehaviourMessage, &PartyTactics::HandleMessage>
    SetBehaviourMessageHandler;
template <> inline SetBehaviourMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void *);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_SetBehaviourMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, LoadPresetMessage, &PartyTactics::HandleMessage>
    LoadPresetMessageHandler;
template <> inline LoadPresetMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void *);
    *reinterpret_cast<Callback *>(&handlerFn) = &PartyTactics::HandleMessage_LoadPresetMessage;
}

static __forceinline void RegisterNamedAttribute(PartyTactics &tactics, const ECBase::ECString &name,
                                                 SmartData::IAttribute *attribute, unsigned int &memberId)
{
    memberId = Crc32Wide(name.c_str(), name.size());
    tactics.AddMember(memberId, attribute);
    tactics.SetMemberName(const_cast<ECBase::ECString *>(&name), memberId);
}

template <> void MessageFactoryRegistry::RegisterText<DirtyPresetMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<LoadPresetMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<SavePresetMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<SetBehaviourMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<RefreshTacticsDataMessage>(const ECBase::ECString &);
template <> void MessageFactoryRegistry::RegisterText<ValidateActionMessage>(const ECBase::ECString &);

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

// FUNCTION: 0x007AC3E0
DAO_IMPLEMENT_CLASS_INFO(PartyTactics, SmartData::SmartObject::StaticClassInfo())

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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&DirtyPresetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)PartyTactics::StaticClassInfo(), (unsigned int *)&SetBehaviourMessage::s_classInfo,
                   (unsigned int)h);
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&RefreshTacticsDataMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007AD9B0
void PartyTactics::WriteEntriesToSave(Gff4::BlockRef *saveBlock, ECBase::ECDynArray<PartyTacticEntry *> *entryVector)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    saveBlock->GetStructListField(&list, 0x41b8);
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
void *PartyTactics::GetEntryAt(unsigned int index)
{
    PartyTacticEntry *result = 0;
    if (index < tacticsList.GetValueAddress()->InlineSize())
        result = (*tacticsList.GetValueAddress())[index];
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
        result = static_cast<SmartData::Attribute<int> *>(ids->GetAt(presetIndex.Get()))->Get();
    } while (0);
    return result;
}

// FUNCTION: 0x007ADB40
void PartyTactics::SetPresetId(int presetId)
{
    int presetIndexFound = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> > *ids = presetIdList.GetValueAddress();
    for (;;)
    {
        if ((unsigned int)presetIndexFound >= ids->InlineSize())
        {
            presetIndexFound = -1;
            break;
        }
        if (PresetIdAt(*ids, presetIndexFound).Get() == presetId)
        {
            break;
        }
        ++presetIndexFound;
    }
    if (presetIndexFound < 0)
    {
        return;
    }

    ECBase::ECDynArray<PartyTacticEntry *> *entries = tacticsList.GetValueAddress();
    for (unsigned int j = 0; j < entries->std::vector<PartyTacticEntry *>::size(); ++j)
    {
        (*entries)[j]->Reset();
    }

    CScriptEvent *ev = new CScriptEvent();
    ev->creator = ownerId;
    ev->SetObject(0, ownerId);
    ev->SetInteger(0, presetId);
    ev->type = 0x53;
    g_clientExoApp->aiMaster->DeliverNow(ownerId, ownerId, 10, ev);

    *presetIndex.GetValueAddress() = presetIndexFound;
    *presetType.GetValueAddress() = 2;
    presetType.NotifyObservers();
    presetIndex.NotifyObservers();
    tacticsList.NotifyObservers();
}

// FUNCTION: 0x007ADCF0
void *PartyTactics::EntryOf(int id, int index)
{
    void *result = 0;
    PartyTactics *self = Of(id);
    if (self != 0)
    {
        result = self->GetEntryAt(index);
    }
    return result;
}

// FUNCTION: 0x007ADD20
void PartyTacticEntry::ReadFromSave(void *saveStruct)
{
    Gff4::BlockRef *block = (Gff4::BlockRef *)saveStruct;
    if (block->block != 0)
    {
        saveStruct = 0;
        enabled.Set(block->GetUInt8(0x41b9, (unsigned char *)&saveStruct) != 0);
        saveStruct = 0;
        target.Set(block->GetUInt8(0x41ba, (unsigned char *)&saveStruct));
        saveStruct = 0;
        condition.Set(block->GetUInt16(0x41bb, (short *)&saveStruct));
        saveStruct = 0;
        command.Set(block->GetRawDword(0x41bc, (unsigned int *)&saveStruct));
        saveStruct = 0;
        commandParam.Set(block->GetRawDword(0x41bd, (unsigned int *)&saveStruct));
        if (block->HasField(0x41c5))
        {
            saveStruct = 0;
            itemTag = block->GetStringById(0x41c5, &saveStruct);
            saveStruct = 0;
            itemResRef = block->GetStringById(0x41c6, &saveStruct);
        }
        saveStruct = (void *)0xffffffff;
        targetId.Set(block->GetRawDword(0x41b2, (unsigned int *)&saveStruct));
        saveStruct = (void *)0xffffffff;
        conditionId.Set(block->GetRawDword(0x41b3, (unsigned int *)&saveStruct));
    }
}

// FUNCTION: 0x007ADF40
void PartyTactics::Save(Gff4::BlockRef *gffStruct)
{
    if (gffStruct->block)
    {
        Gff4::BlockRef local_30 = gffStruct->GetStructField(0x41b6);
        if (local_30.block)
        {
            *(unsigned char *)&gffStruct = enabled.Get();
            local_30.SetUInt8(0x41b7, &gffStruct);
            if (local_30.HasField(0x41c0))
            {
                *(unsigned char *)&gffStruct = dirty.Get();
                local_30.SetUInt8(0x41c0, &gffStruct);
                *(unsigned char *)&gffStruct = presetType.Get();
                local_30.SetUInt8(0x41c1, &gffStruct);
                *(unsigned char *)&gffStruct = presetIndex.Get();
                local_30.SetUInt8(0x41c2, &gffStruct);
                unsigned count, j;
                Gff4::BlockRef local_24;
                local_30.GetStructFieldRef(&local_24, 0x41c3);
                if (local_24.block)
                {
                    ECBase::ECDynArray<SmartData::Attribute<int> > *pv = presetIdList.GetValueAddress();
                    if (!pv->RawFirst())
                        count = 0;
                    else
                        count = pv->InlineSize();
                    local_24.ResizeList(count);
                    j = 0;
                    if (j < count)
                    {
                        do
                        {
                            *(volatile unsigned char *)&gffStruct = (unsigned char)(*pv)[j].Get();
                            local_24.SetListUInt8(j, (unsigned char *)&gffStruct);
                            ++j;
                        } while (j < count);
                    }
                }
                Gff4::BlockRef local_18;
                local_30.GetStructListField(&local_18, 0x41c4);
                if (local_18.block)
                {
                    count = customPresets.InlineSize();
                    local_18.ResizeList(count);
                    for (j = 0; j < count; j++)
                    {
                        Gff4::BlockRef local_c;
                        local_18.GetStructListElement(&local_c, j);
                        if (local_c.block)
                            WriteEntriesToSave(&local_c, &customPresets[j]);
                    }
                }
            }
            WriteEntriesToSave(&local_30, tacticsList.GetValueAddress());
        }
    }
}

// FUNCTION: 0x007AE160
void PartyTactics::CopyEntryValues(TacticArray *destination, TacticArray *source)
{
    TacticArray *const &d = destination;
    TacticArray *const &s = source;
    PartyTacticEntry **first = d->RawFirst();
    unsigned n;
    if (!first)
        n = 0;
    else
    {
        _ReadWriteBarrier();
        n = d->RawLast() - first;
    }
    if (n == s->InlineSize())
    {
        for (unsigned i = 0; i < n; ++i)
        {
            (*d)[i]->command = (*s)[i]->command;
            (*d)[i]->commandParam = (*s)[i]->commandParam;
            (*d)[i]->condition = (*s)[i]->condition;
            (*d)[i]->conditionId = (*s)[i]->conditionId;
            (*d)[i]->enabled = (*s)[i]->enabled;
            (*d)[i]->target = (*s)[i]->target;
            (*d)[i]->targetId = (*s)[i]->targetId;
        }
    }
}

// FUNCTION: 0x007AE4B0
bool PartyTactics::HandleMessage_LoadPresetMessage(void *message)
{
    const LoadPresetMessage *msg = static_cast<const LoadPresetMessage *>(message);
    SmartData::Attribute<bool> *volatile dirtyPtr = &dirty;
    *(bool *)dirty.GetValueAddress() = false;
    if (msg->presetType == 2)
    {
        *(bool *)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg->presetIndex;
        if (index >= 0)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > *ids =
                (ECBase::ECDynArray<SmartData::Attribute<int> > *)presetIdList.GetValueAddress();
            int count = ids->InlineSize();
            if (index < count)
            {
                SmartData::Attribute<int> *a = (SmartData::Attribute<int> *)ids->GetAt(index);
                int presetId = a->Get();
                if (presetId != 0)
                {
                    SetPresetId(presetId);
                    if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0)
                    {
                        CCModule *m = g_clientExoApp->GetModule();
                        m->field_0x498->SendEvent(0x430, 0);
                    }
                }
            }
        }
    }
    else if (msg->presetType == 1)
    {
        *(bool *)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg->presetIndex;
        if (index >= 0)
        {
            int count = customPresets.InlineSize();
            if (index < count)
            {
                ECBase::ECDynArray<PartyTacticEntry *> *src =
                    (ECBase::ECDynArray<PartyTacticEntry *> *)customPresets.At(index);
                CopyEntryValues(tacticsList.GetValueAddress(), src);
                *(int *)presetIndex.GetValueAddress() = msg->presetIndex;
                *(int *)presetType.GetValueAddress() = 1;
                presetType.NotifyObservers();
                presetIndex.NotifyObservers();
                tacticsList.NotifyObservers();
                if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0)
                {
                    CCModule *m = g_clientExoApp->GetModule();
                    m->field_0x498->SendEvent(0x430, 0);
                }
            }
        }
    }
    else
    {
        *(bool *)enabled.GetValueAddress() = false;
        enabled.NotifyObservers();
        *(int *)presetIndex.GetValueAddress() = 0;
        *(int *)presetType.GetValueAddress() = 0;
        presetType.NotifyObservers();
        presetIndex.NotifyObservers();
        ECBase::ECDynArray<PartyTacticEntry *> *list = tacticsList.GetValueAddress();
        for (unsigned int i = 0; i < ((std::vector<unsigned int> *)list)->size(); ++i)
        {
            (*list)[i]->Reset();
            SmartData::Attribute<bool> &flag = (*list)[i]->enabled;
            flag.Set(false);
        }
        tacticsList.NotifyObservers();
    }
    dirtyPtr->NotifyObservers();
    return true;
}

// FUNCTION: 0x007AE780
bool PartyTactics::HandleMessage_SavePresetMessage(void *message)
{
    ECBase::ECDynArray<PartyTacticEntry *> *src;
    SavePresetMessage *m = (SavePresetMessage *)message;
    int index = m->field4;
    if (index >= 0)
    {
        if (index < (int)customPresets.size())
        {
            src = &customPresets[index];
            CopyEntryValues(src, tacticsList.GetValueAddress());
            int *pi = (int *)presetIndex.GetValueAddress();
            *pi = m->field4;
            int *pt = (int *)presetType.GetValueAddress();
            *pt = 1;
            unsigned char *pd = (unsigned char *)dirty.GetValueAddress();
            *pd = 0;
            dirty.NotifyObservers();
            presetType.NotifyObservers();
            presetIndex.NotifyObservers();
        }
    }
    return true;
}

// FUNCTION: 0x007AE850
void PartyTactics::RegisterHandler_LoadPresetMessage()
{
    LoadPresetMessageHandler *h = new LoadPresetMessageHandler;
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0)
    {
        LoadPresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&LoadPresetMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x007AE8D0
void PartyTactics::RegisterHandler_SavePresetMessage()
{
    SavePresetMessageHandler *h = new SavePresetMessageHandler;
    if ((SavePresetMessage::GetType::s_guard & 1) == 0)
    {
        SavePresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SavePresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&SavePresetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

static __forceinline const unsigned &PartyPoolMemberAt(const ECBase::ECDynArray<unsigned> &pool, unsigned index)
{
    const unsigned *first = pool.RawFirst();
    if (!first || index >= pool.InlineSize())
        return ECBase::ECDynArray<unsigned>::s_default;
    _ReadWriteBarrier();
    return first[index];
}

// FUNCTION: 0x007AEB50
bool PartyTactics::ListConditions(int conditionBase, int target, std::vector<unsigned int> *ids,
                                  std::vector<unsigned int> *objects)
{
    struct
    {
        int active;
        int base;
        unsigned object;
        int count;
    } values;
    bool result = false;
    C2DASource *table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        values.count = table->vf14();
        int row = 0;
        if (values.count > 0)
            do
            {
                unsigned int rowId = 0;
                unsigned char perMember;
                unsigned char allowsTargetOne;
                table->GetIntByRowIndex(row, 0x66fbc936, (int *)&rowId);
                bool ok = table->GetIntByRowId(rowId, 0x2a1af533, &values.active);
                ok = ok & table->GetIntByRowId(rowId, 0x56bb2ec7, &values.base);
                ok = ok & table->GetBoolByRowId(rowId, 0x1f36ea4e, &perMember);
                ok = ok & table->GetBoolByRowId(rowId, 0x0a7453a1, &allowsTargetOne);
                if (ok && values.active != 0 && values.base == conditionBase && (allowsTargetOne == 1 || target != 1))
                {
                    if (perMember != 0)
                    {
                        for (int idx = 0; idx < party->GetPartyPoolCount(); ++idx)
                        {
                            unsigned int memberId = PartyPoolMemberAt(*party->poolMembers.GetValueAddress(), idx);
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
                                    values.object = memberId;
                                    objects->push_back(values.object);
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
                            values.object = 0xffffffff;
                            objects->push_back(values.object);
                        }
                    }
                }
                ++row;
            } while (row < values.count);
    }
    return result;
}

// FUNCTION: 0x007AED50
bool __cdecl PartyTactics::ListAbilities(unsigned int creature, int target, int conditionBase, void *out)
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
                ECBase::ECDynArray<unsigned int> *vec =
                    static_cast<ECBase::ECDynArray<unsigned int> *>(stats->GetAbilityVector(idx));
                unsigned int k = 0;
                if (k < vec->size())
                {
                    do
                    {
                        unsigned int rowId = (*vec)[k];
                        int i18, ic, i8, i14;
                        bool b1 = t1->GetIntByRowId(rowId, 0xacefc4c2, &i18);
                        b1 &= t1->GetIntByRowId(rowId, 0xf642429, &ic);
                        b1 &= t1->GetIntByRowId(rowId, 0x2eb7565c, &i8);
                        b1 &= t1->GetIntByRowId(rowId, 0x50a30845, &i14);
                        bool hit = false;
                        bool all = b1;
                        if (all && i18 == 4 && i14 != 0)
                        {
                            bool f = (targetBit & 7) != 0;
                            if (cond == 0)
                            {
                                hit = f || ic == 1;
                            }
                            else
                            {
                                hit = f && i8 != 0;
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
                            ((std::vector<unsigned int> *)out)->push_back(tmp);
                        }
                        k = k + 1;
                    } while (k < (unsigned int)vec->size());
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x007AEF50
bool PartyTactics::ListModalAbilities(unsigned int creature, void *out)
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
                ECBase::ECDynArray<unsigned int> *v = (ECBase::ECDynArray<unsigned int> *)stats->GetAbilityVector(slot);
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
                        ((std::vector<unsigned int> *)out)->push_back(copy);
                    }
                }
            }
        }
    }
    return result;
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
    entries->resize(n);
    for (unsigned j = old; j < n; ++j)
    {
        (*entries)[j] = new PartyTacticEntry;
    }
}

// FUNCTION: 0x007AF420
void PartyTactics::ReadEntriesFromSave(void *saveBlock, ECBase::ECDynArray<PartyTacticEntry *> *entryVector)
{
    SaveEntry entry;
    Gff4::BlockRef list;
    SaveEntry elem;

    ((Gff4::BlockRef *)saveBlock)->GetStructListField(&list, 0x41b8);
    if (list.block != 0)
    {
        entry.a = 0;
        entry.b = 0;
        entry.c = 0;
        unsigned int n = list.GetListCount();
        ResizeEntries(entryVector, n);
        for (unsigned int index = 0; index < n; ++index)
        {
            SaveEntry *src = (SaveEntry *)list.GetStructListElement(&elem, index);
            entry.a = src->a;
            entry.b = src->b;
            entry.c = src->c;
            if (entry.a != 0)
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
bool PartyTactics::ListBaseConditions(int target, void *out)
{
    bool result = false;
    C2DASource *a = g_rules->gdaStore->FindTable(0x8b);
    C2DASource *b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0)
    {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int *)&baseMask) && baseMask != 0)
        {
            // Slot 0x14 returns the row count; the verified header leaves its return
            // type void.
            int count = a->vf14();
            for (int i = 0; i < count; ++i)
            {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int *)&rowId);
                int c;
                unsigned int m;
                bool ok1 = a->GetIntByRowId(rowId, 0x2a1af533, &c);
                bool ok2 = a->GetIntByRowId(rowId, 0x77485db5, (int *)&m);
                if ((ok1 & ok2) && c != 0 && (baseMask & m) != 0 && PartyTactics::ListConditions(rowId, target, 0, 0))
                {
                    result = true;
                    if (out == 0)
                    {
                        return true;
                    }
                    ((std::vector<unsigned int> *)out)->push_back(rowId);
                }
            }
        }
    }
    return result;
}

// Attribute::Get's body, visible from here on as the original's was: ListItems
// 0x007AF6C0 keeps the item array's start in a register across abilityId.Get(),
// which the compiler does only when it can see Get leaves the array alone.
namespace SmartData
{
template <class T, template <class> class L, template <class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get() throw()
{
    return this->value;
}
} // namespace SmartData

// FUNCTION: 0x007AF6C0
bool __cdecl PartyTactics::ListItems(int target, std::vector<unsigned int> *out)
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
                        CCItem &current = **static_cast<CCItem **>(items.At(index));
                        const unsigned int &id = current.CGameObject_data.Get();
                        // the callers' arrays are of int (GuiFSCommand, IsCommandValid):
                        // the int vector's push_back
                        reinterpret_cast<std::vector<int> *>(out)->push_back(reinterpret_cast<const int &>(id));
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
    unsigned int a = PartyTacticEntry::DefineSaveStruct(file);
    Gff4::Template x(0x314c5450);
    Add(x, 0x41b8, a | 0xc0000000);
    unsigned int b = file->AddTemplate(&x);
    Gff4::Template y(0x31545450);
    Add(y, 0x41b8, a | 0xc0000000);
    Add(y, 0x41b7, 0);
    Add(y, 0x41c0, 0);
    Add(y, 0x41c1, 0);
    Add(y, 0x41c2, 0);
    Add(y, 0x41c3, 0x80000000);
    Add(y, 0x41c4, b | 0xc0000000);
    Add(*builder, 0x41b6, file->AddTemplate(&y) | 0x40000000);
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
        Gff4::BlockRef a = root->GetStructField(0x41b6);
        if (a.block != 0)
        {
            {
                int zero = 0;
                enabled.Set(a.GetUInt8(0x41b7, (unsigned char *)&zero) != 0);
            }
            if (a.HasField(0x41c0))
            {
                {
                    unsigned char def = (unsigned char)dirty.Get();
                    dirty.Set(a.GetUInt8(0x41c0, &def) != 0);
                }

                {
                    unsigned char def = (unsigned char)presetType.Get();
                    presetType.Set(a.GetUInt8(0x41c1, &def));
                }

                {
                    unsigned char def = (unsigned char)presetIndex.Get();
                    presetIndex.Set(a.GetUInt8(0x41c2, &def));
                }

                Gff4::BlockRef L;
                a.GetStructFieldRef(&L, 0x41c3);
                if (L.block != 0)
                {
                    unsigned int count = L.GetListCount();
                    ECBase::ECDynArray<IntAttr> *ids = presetIdList.GetValueAddress();
                    ids->Resize(count);
                    unsigned int i = 0;
                    if (count > 0)
                    {
                        do
                        {
                            (*ids)[i].Set(L.GetListElementByte(i));
                        } while (++i < count);
                    }
                }

                Gff4::BlockRef list;
                a.GetStructListField(&list, 0x41c4);
                if (list.block != 0)
                {
                    unsigned int cnt = customPresets.InlineSize();
                    unsigned int lc = list.GetListCount();
                    if (cnt < lc)
                    {
                        cnt = customPresets.InlineSize();
                    }
                    else
                    {
                        cnt = list.GetListCount();
                    }
                    unsigned int k = 0;
                    if (cnt > 0)
                    {
                        do
                        {

                            Gff4::BlockRef tmp;
                            list.GetStructListElement(&tmp, k);
                            if (tmp.block != 0)
                            {
                                ReadEntriesFromSave(&tmp, &customPresets[k]);
                            }
                        } while (++k < cnt);
                    }
                }
            }
            ReadEntriesFromSave(&a, tacticsList.GetValueAddress());
        }
    }
}

// FUNCTION: 0x007AFE80
bool PartyTactics::ListCommands(unsigned int creature, int target, int conditionBase, void *out)
{
    bool local_1d = false;
    C2DASource *a = g_rules->gdaStore->FindTable(0x8d);
    C2DASource *b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0)
    {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int *)&baseMask) && baseMask != 0)
        {
            int count = a->vf14();
            for (int i = 0; i < count; ++i)
            {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int *)&rowId);
                int c1;
                unsigned int m;
                int c2;
                int c3;
                bool okAll = a->GetIntByRowId(rowId, 0x2a1af533, &c1);
                okAll = okAll & a->GetIntByRowId(rowId, 0x77485db5, (int *)&m);
                okAll = okAll & a->GetIntByRowId(rowId, 0xacefc4c2, &c2);
                bool ok4 = a->GetIntByRowId(rowId, 0x58d1de43, &c3);
                if ((okAll & ok4) && c1 != 0 && (baseMask & m) != 0)
                {
                    bool valid = c2 == 0;
                    if (!valid)
                    {
                        bool cVar5;
                        if (c2 == 4)
                        {
                            if (c3 == 0)
                            {
                                cVar5 = ListAbilities(creature, target, conditionBase, 0);
                            }
                            else
                            {
                                cVar5 = ListItems(target, 0);
                            }
                        }
                        else
                        {
                            if (c2 != 2)
                            {
                                continue;
                            }
                            cVar5 = ListModalAbilities(creature, 0);
                        }
                        valid = cVar5;
                    }
                    if (valid)
                    {
                        local_1d = true;
                        if (out == 0)
                        {
                            return true;
                        }
                        ((std::vector<unsigned int> *)out)->push_back(rowId);
                    }
                }
            }
        }
    }
    return local_1d;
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
        ListItems(target, reinterpret_cast<std::vector<unsigned int> *>(&items));
        int ability = param;
        if (items.VectorContains(ability))
        {
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x007B0170
bool PartyTactics::HandleMessage_ValidateActionMessage(void *message)
{
    void *pvVar1 = message;
    void *pvVar3 = tacticsList.GetValueAddress();
    int local_8 = 0;
    PartyTacticEntry **piVar5 = ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]);
    int iVar4 = (*piVar5)->condition.Get();
    C2DASource *table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0)
    {
        table->GetIntByRowId(iVar4, 0x56bb2ec7, &local_8);
    }
    if (!PartyTactics::IsCommandValid(ownerId, (*ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]))->target.Get(), local_8,
                                      (*ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]))->command.Get(),
                                      (*ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]))->commandParam.Get(),
                                      (*ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]))->commandItem.Get()))
    {
        piVar5 = ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]);
        (*piVar5)->command.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]);
        (*piVar5)->commandParam.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int *)pvVar1)[1]);
        (*piVar5)->commandItem.Set(-1);
    }
    return true;
}

// FUNCTION: 0x007B0810
void PartyTactics::RegisterHandler_ValidateActionMessage()
{
    ValidateActionMessageHandler *h = new ValidateActionMessageHandler;
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0)
    {
        ValidateActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ValidateActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&ValidateActionMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007B08D0
PartyTactics::~PartyTactics()
{
    SetNumTactics(0);
}

// FUNCTION: 0x007B09C0
Messages::ClassInfo *PartyTactics::GetClassInfo()
{
    return (Messages::ClassInfo *)(StaticClassInfo());
}

// FUNCTION: 0x007B0D20
void PartyTactics::RegisterMessageHandlers()
{
    PartyTactics *self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_LoadPresetMessage();
    self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_SavePresetMessage();
    self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_DirtyPresetMessage();
    self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_SetBehaviourMessage();
    self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_RefreshTacticsDataMessage();
    self = (PartyTactics *)MessageRegistry::Get();
    self->RegisterHandler_ValidateActionMessage();
}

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
    : ownerId(ownerId), enabled((*(bool *)&ownerId = true, *(bool *)&ownerId)),
      tacticsList(ECBase::ECDynArray<PartyTacticEntry *>(0)), presetIdList(ECBase::ECDynArray<IntAttr>(0)),
      customPresets(0), numCustomSlots((*(int *)&ownerId = 3, *(int *)&ownerId)),
      presetIndex((*(int *)&ownerId = 0, *(int *)&ownerId)), presetType((*(int *)&ownerId = 1, *(int *)&ownerId)),
      dirty((*(bool *)&ownerId = false, *(bool *)&ownerId))
{
    MessageFactoryRegistry::Get()->RegisterText<DirtyPresetMessage>(L"DirtyPresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<LoadPresetMessage>(L"LoadPresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<SavePresetMessage>(L"SavePresetMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetBehaviourMessage>(L"SetBehaviourMessage");
    MessageFactoryRegistry::Get()->RegisterText<RefreshTacticsDataMessage>(L"RefreshTacticsDataMessage");
    MessageFactoryRegistry::Get()->RegisterText<ValidateActionMessage>(L"ValidateActionMessage");
    RegisterNamedAttribute(*this, L"Enabled", &enabled, ownerId);
    AddNamedMember(L"TacticsList", &tacticsList);
    AddNamedMember(L"PresetIdList", &presetIdList);
    AddNamedMember(L"NumCustomSlots", &numCustomSlots);
    AddNamedMember(L"PresetIndex", &presetIndex);
    AddNamedMember(L"PresetType", &presetType);
    AddNamedMember(L"Dirty", &dirty);
    customPresets.resize(numCustomSlots.Get());
    SetNumTactics(4);
}

// FUNCTION: 0x007B0A80
bool __cdecl PartyTactics::ListTargets(unsigned int creature, std::vector<unsigned int> *ids,
                                       std::vector<unsigned int> *objects)
{
    bool found = false;
    unsigned char perMember;
    struct
    {
        int active;
        unsigned int objectId;
        int count;
    } values;
    CCParty *volatile party;

    unsigned heroValue;
    const unsigned &hero = heroValue;
    int i;
    C2DASource *table = g_rules->gdaStore->FindTable(0x8c);
    if (table != 0)
    {
        party = g_clientExoApp->GetParty();
        heroValue = ((CCParty *&)party)->GetHero();
        values.count = table->vf14();
        i = 0;
        if (i < values.count)
            do
            {
                unsigned int row = 0;
                table->GetIntByRowIndex(i, 0x66fbc936, (int *)&row);
                bool hasActive = table->GetIntByRowId((int)row, 0x2a1af533, &values.active);
                bool hasPerMember = table->GetBoolByRowId((int)row, 0x1f36ea4e, &perMember);
                if ((hasActive & hasPerMember) && values.active != 0)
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
                                    PartyTactics::ListCommands(creature, (int)row, 0, 0))
                                {
                                    found = true;
                                    if (ids == 0)
                                    {
                                        return true;
                                    }
                                    ids->push_back(row);
                                    if (objects != 0)
                                    {
                                        values.objectId = memberId;
                                        objects->push_back(values.objectId);
                                    }
                                }
                                ++memberIndex;
                            } while (memberIndex < party->GetPartyPoolCount());
                        }
                    }
                    else
                    {
                        if ((creature != hero || row != 5) && PartyTactics::ListCommands(creature, (int)row, 0, 0))
                        {
                            found = true;
                            if (ids == 0)
                            {
                                return true;
                            }
                            ids->push_back(row);
                            if (objects != 0)
                            {
                                values.objectId = 0xffffffff;
                                objects->push_back(values.objectId);
                            }
                        }
                    }
                }
                i = i + 1;
            } while (i < values.count);
    }
    return found;
}
