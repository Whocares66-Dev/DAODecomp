#include "PartyTactics.h"
#include "ECBase/ECDynArray.h"
#include "PartyTacticEntry.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "SmartData/Attribute.h"
#include "dao_vc8_intrin.h"
#include "SmartData/IAttribute.h"
#include "CDataArrays.h"
#include <vector>
#include "SavePresetMessage.h" // verified class header (tools/adopt.py)
#include "Stub.h"
#include "SavePresetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CRules.h"
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include "SaveEntry.h"
#include "Gff4/BlockRef.h"
#include "GdaStore.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Messages/Private/ObserverArray.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "DirtyPresetMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"

#pragma intrinsic(_ReadBarrier)
#define HasMember(id)                                                                                                  \
    HasMember(id);                                                                                                     \
    static const int hasMemberPureSpecifier
#define GetMemberId(name)                                                                                              \
    GetMemberId(name);                                                                                                 \
    static const int getMemberIdPureSpecifier
#undef GetMemberId
#undef HasMember

template <> std::vector<PartyTacticEntry*>::size_type std::vector<PartyTacticEntry*>::size() const;

class PartyTacticEntry;

namespace ECBase
{
template <> __forceinline SmartData::Attribute<int>& ECDynArray<SmartData::Attribute<int> >::operator[](unsigned int i)
{
    SmartData::Attribute<int>* first = this->_Myfirst;
    _ReadBarrier();
    if (i < (first ? (unsigned)(this->_Mylast - first) : 0))
        return first[i];
    return s_default;
}
}

class CScriptEvent;

extern CClientExoApp* g_clientExoApp;

struct PartyTacticEntry;

extern "C" void __cdecl _invalid_parameter_noinfo();

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SavePresetMessage, &PartyTactics::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_SavePresetMessage;
}

extern CRules* g_rules;

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

extern "C" void __cdecl _invalid_parameter_noinfo(void);

__forceinline void Add(Gff4::Template& t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

__forceinline PartyTacticEntry** ElementAt(void* list, unsigned int idx)
{
    return &(*(ECBase::ECDynArray<PartyTacticEntry*>*)list)[idx];
}

template <> void std::vector<ECBase::ECDynArray<PartyTacticEntry*> >::_Tidy() throw();

extern int DAT_00c389dc;

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, DirtyPresetMessage, &PartyTactics::HandleMessage> DirtyPresetMessageHandler;
template <> inline DirtyPresetMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_DirtyPresetMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, RefreshTacticsDataMessage, &PartyTactics::HandleMessage> RefreshTacticsDataMessageHandler;
template <> inline RefreshTacticsDataMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_RefreshTacticsDataMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, ValidateActionMessage, &PartyTactics::HandleMessage> ValidateActionMessageHandler;
template <> inline ValidateActionMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (PartyTactics::*Callback)(void* message);
    *reinterpret_cast<Callback*>(&handlerFn) = &PartyTactics::HandleMessage_ValidateActionMessage;
}

// From src/AI/0x007AC000_PartyTactics_TargetTypeToAbilityTargetBit.cpp
// FUNCTION: 0x007AC000
unsigned int PartyTactics::TargetTypeToAbilityTargetBit(unsigned int targetType)
{
    unsigned int result = 2;
    if (targetType == 1) {
        return 1;
    }
    if (targetType == 3) {
        result = 4;
    }
    return result;
}

// From src/AI/PartyTactics.cpp
// FUNCTION: 0x007AC3E0
DAO_IMPLEMENT_CLASS_INFO(PartyTactics, SmartData::SmartObject::StaticClassInfo())

// From src/AI/0x007AD070_PartyTactics_RefreshAllItems.cpp
// FUNCTION: 0x007AD070
void PartyTactics::RefreshAllItems(bool flag)
{
    ECBase::ECDynArray<PartyTacticEntry*>* list = tacticsList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0) {
        do {
            PartyTacticEntry** pp = &(*list)[i];
            (*pp)->RefreshItem(flag);
            ++i;
        } while (i < list->size());
    }
}

// FUNCTION: 0x007AD0D0
PartyTactics* PartyTactics::Of(unsigned int id)
{
    PartyTactics* result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature) result = creature->tactics.Get();
    return result;
}

// From src/AI/0x007AD100_PartyTactics_HandleMessage_DirtyPresetMessage.cpp
// FUNCTION: 0x007AD100
bool PartyTactics::HandleMessage_DirtyPresetMessage(void* message)
{
    *dirty.GetValueAddress() = true;
    dirty.NotifyObservers();
    return true;
}

// FUNCTION: 0x007AD120
bool PartyTactics::HandleMessage_SetBehaviourMessage(void* message)
{
    int* msg = (int*)message;
    CCCreature* creature = g_clientExoApp->GetCreatureById(ownerId);
    if (creature != 0) {
        creature->stats.Get()->SetBase(0x12, (float)msg[1], 1);
        creature->stats.Get()->RefreshCreatureAttributes();
    }
    return true;
}

// From src/AI/0x007AD170_PartyTactics_HandleMessage_RefreshTacticsDataMessage.cpp
// FUNCTION: 0x007AD170
bool PartyTactics::HandleMessage_RefreshTacticsDataMessage(void* message)
{
    int* msg = (int*)message;
    RefreshAllItems(msg[1] != 0);
    return true;
}

// FUNCTION: 0x007AD190
void PartyTactics::RegisterHandler_DirtyPresetMessage()
{
    DirtyPresetMessageHandler* h = new DirtyPresetMessageHandler;
    if ((DAT_00c389dc & 1) == 0) {
        DAT_00c389dc |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DirtyPresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&DirtyPresetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007AD290
void PartyTactics::RegisterHandler_RefreshTacticsDataMessage()
{
    RefreshTacticsDataMessageHandler* h = new RefreshTacticsDataMessageHandler;
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0) {
        RefreshTacticsDataMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshTacticsDataMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&RefreshTacticsDataMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/AI/0x007ADB40_PartyTactics_SetPresetId.cpp
// FUNCTION: 0x007ADB40
void PartyTactics::SetPresetId(int presetId)
{
    int presetIndexFound = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> >* ids = presetIdList.GetValueAddress();
    for (;;) {
        if ((unsigned int)presetIndexFound >= ids->InlineSize()) {
            presetIndexFound = -1;
            break;
        }
        if ((*ids)[presetIndexFound].Get() == presetId) {
            break;
        }
        ++presetIndexFound;
    }
    if (presetIndexFound < 0) {
        return;
    }

    ECBase::ECDynArray<PartyTacticEntry*>* entries = tacticsList.GetValueAddress();
    for (unsigned int j = 0; j < entries->std::vector<PartyTacticEntry*>::size(); ++j) {
        (*entries)[j]->Reset();
    }

    CScriptEvent* ev = new CScriptEvent();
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

// From src/AI/0x007ADCF0_PartyTactics_EntryOf.cpp
// FUNCTION: 0x007ADCF0
void* PartyTactics::EntryOf(int id, int index)
{
    void* result = 0;
    PartyTactics* self = Of(id);
    if (self != 0) {
        result = self->GetEntryAt(index);
    }
    return result;
}

// From src/AI/0x007AE780_PartyTactics_HandleMessage_SavePresetMessage.cpp
// FUNCTION: 0x007AE780
bool PartyTactics::HandleMessage_SavePresetMessage(void* message)
{
    ECBase::ECDynArray<PartyTacticEntry*>* src;
    SavePresetMessage* m = (SavePresetMessage*)message;
    int index = m->field4;
    if (index >= 0) {
        if (index < (int)customPresets.size()) {
            src = &customPresets[index];
            CopyEntryValues(src, tacticsList.GetValueAddress());
            int* pi = (int*)presetIndex.GetValueAddress();
            *pi = m->field4;
            int* pt = (int*)presetType.GetValueAddress();
            *pt = 1;
            unsigned char* pd = (unsigned char*)dirty.GetValueAddress();
            *pd = 0;
            dirty.NotifyObservers();
            presetType.NotifyObservers();
            presetIndex.NotifyObservers();
        }
    }
    return true;
}

// From src/AI/0x007AE8D0_PartyTactics_RegisterHandler_SavePresetMessage.cpp
// FUNCTION: 0x007AE8D0
void PartyTactics::RegisterHandler_SavePresetMessage()
{
    Handler* h = new Handler;
    if ((SavePresetMessage::GetType::s_guard & 1) == 0) {
        SavePresetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SavePresetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&SavePresetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/AI/0x007AEF50_PartyTactics_ListModalAbilities.cpp
// FUNCTION: 0x007AEF50
bool PartyTactics::ListModalAbilities(unsigned int creature, void* out)
{
    bool result = false;
    unsigned int idx;
    CCCreature* obj = g_clientExoApp->GetCreatureById(creature);
    if (obj != 0) {
        CCCreatureStats* stats = obj->stats.Get();
        C2DASource* table = g_rules->gdaStore->FindTable(1);
        if (stats != 0 && table != 0) {
            for (unsigned int slot = 1; slot <= 3; ++slot) {
                ECBase::ECDynArray<unsigned int>* v = (ECBase::ECDynArray<unsigned int>*)stats->GetAbilityVector(slot);
                for (idx = 0; idx < v->size(); ++idx) {
                    unsigned int rowId = (*v)[idx];
                    int c;
                    int d;
                    bool ok1 = table->GetIntByRowId(rowId, 0xacefc4c2, &c);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &d);
                    if ((ok1 & ok2) && c == 2 && d != 0) {
                        result = true;
                        if (out == 0) {
                            return true;
                        }
                        unsigned int copy = rowId;
                        ((std::vector<unsigned int>*)out)->push_back(copy);
                    }
                }
            }
        }
    }
    return result;
}

// From src/AI/0x007AF420_PartyTactics_ReadEntriesFromSave.cpp
// FUNCTION: 0x007AF420
void PartyTactics::ReadEntriesFromSave(void* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    SaveEntry entry;
    Gff4::BlockRef list;
    SaveEntry elem;

    ((Gff4::BlockRef*)saveBlock)->GetStructListField(&list, 0x41b8);
    if (list.block != 0) {
        entry.a = 0;
        entry.b = 0;
        entry.c = 0;
        unsigned int n = list.GetListCount();
        ResizeEntries(entryVector, n);
        for (unsigned int index = 0; index < n; ++index) {
            SaveEntry* src = (SaveEntry*)list.GetStructListElement(&elem, index);
            entry.a = src->a;
            entry.b = src->b;
            entry.c = src->c;
            if (entry.a != 0) {
                (*entryVector)[index]->ReadFromSave(&entry);
            }
        }
    }
}

// From src/AI/0x007AF570_PartyTactics_ListBaseConditions.cpp
// FUNCTION: 0x007AF570
bool PartyTactics::ListBaseConditions(int target, void* out)
{
    bool result = false;
    C2DASource* a = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0) {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int*)&baseMask) && baseMask != 0) {
            // Slot 0x14 returns the row count; the verified header leaves its return type void.
            int count = reinterpret_cast<int(__thiscall*)(C2DASource*)>((*reinterpret_cast<void***>(a))[5])(a);
            for (int i = 0; i < count; ++i) {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int*)&rowId);
                int c;
                unsigned int m;
                bool ok1 = a->GetIntByRowId(rowId, 0x2a1af533, &c);
                bool ok2 = a->GetIntByRowId(rowId, 0x77485db5, (int*)&m);
                if ((ok1 & ok2) && c != 0 && (baseMask & m) != 0 && PartyTactics::ListConditions(rowId, target, 0, 0)) {
                    result = true;
                    if (out == 0) {
                        return true;
                    }
                    ((std::vector<unsigned int>*)out)->push_back(rowId);
                }
            }
        }
    }
    return result;
}

// From src/AI/0x007AF850_PartyTactics_DefineSaveStructs.cpp
// FUNCTION: 0x007AF850
void PartyTactics::DefineSaveStructs(Gff4::Template* builder, Gff4::RootedFile* file)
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

// From src/AI/0x007AFB70_PartyTactics_SetNumTactics.cpp
// FUNCTION: 0x007AFB70
void PartyTactics::SetNumTactics(unsigned count)
{
    unsigned n = count;
    ResizeEntries(tacticsList.GetValueAddress(), n);
    unsigned i = 0;
    while (i < customPresets.InlineSize()) {
        ResizeEntries(&customPresets[i], n);
        ++i;
    }
}

// From src/AI/0x007AFE80_PartyTactics_ListCommands.cpp
// FUNCTION: 0x007AFE80
bool PartyTactics::ListCommands(unsigned int creature, int target, int conditionBase, void* out)
{
    bool local_1d = false;
    C2DASource* a = g_rules->gdaStore->FindTable(0x8d);
    C2DASource* b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0) {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int*)&baseMask) && baseMask != 0) {
            int count = reinterpret_cast<int(__thiscall*)(C2DASource*)>((*reinterpret_cast<void***>(a))[5])(a);
            for (int i = 0; i < count; ++i) {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int*)&rowId);
                int c1;
                unsigned int m;
                int c2;
                int c3;
                bool okAll = a->GetIntByRowId(rowId, 0x2a1af533, &c1);
                okAll = okAll & a->GetIntByRowId(rowId, 0x77485db5, (int*)&m);
                okAll = okAll & a->GetIntByRowId(rowId, 0xacefc4c2, &c2);
                bool ok4 = a->GetIntByRowId(rowId, 0x58d1de43, &c3);
                if ((okAll & ok4) && c1 != 0 && (baseMask & m) != 0) {
                    bool valid = c2 == 0;
                    if (!valid) {
                        bool cVar5;
                        if (c2 == 4) {
                            if (c3 == 0) {
                                cVar5 = ListAbilities(creature, target, conditionBase, 0);
                            } else {
                                cVar5 = ListItems(target, 0);
                            }
                        } else {
                            if (c2 != 2) {
                                continue;
                            }
                            cVar5 = ListModalAbilities(creature, 0);
                        }
                        valid = cVar5;
                    }
                    if (valid) {
                        local_1d = true;
                        if (out == 0) {
                            return true;
                        }
                        ((std::vector<unsigned int>*)out)->push_back(rowId);
                    }
                }
            }
        }
    }
    return local_1d;
}

// From src/AI/0x007B0170_PartyTactics_HandleMessage_ValidateActionMessage.cpp
// FUNCTION: 0x007B0170
bool PartyTactics::HandleMessage_ValidateActionMessage(void* message)
{
    void* pvVar1 = message;
    void* pvVar3 = tacticsList.GetValueAddress();
    int local_8 = 0;
    PartyTacticEntry** piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
    int iVar4 = (*piVar5)->condition.Get();
    C2DASource* table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0) {
        table->GetIntByRowId(iVar4, 0x56bb2ec7, &local_8);
    }
    if (!PartyTactics::IsCommandValid(ownerId, (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->target.Get(), local_8,
            (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->command.Get(),
            (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->commandParam.Get(),
            (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->commandItem.Get())) {
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->command.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->commandParam.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->commandItem.Set(-1);
    }
    return true;
}

// FUNCTION: 0x007B0810
void PartyTactics::RegisterHandler_ValidateActionMessage()
{
    ValidateActionMessageHandler* h = new ValidateActionMessageHandler;
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0) {
        ValidateActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ValidateActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&ValidateActionMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/AI/0x007B08D0_PartyTactics_PartyTactics.cpp
// FUNCTION: 0x007B08D0
PartyTactics::~PartyTactics()
{
    SetNumTactics(0);
}

// From src/AI/0x007B09C0_PartyTactics_GetClassInfo.cpp
// FUNCTION: 0x007B09C0
Messages::ClassInfo* PartyTactics::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}

// From src/AI/0x007B0D20_PartyTactics_RegisterMessageHandlers.cpp
// FUNCTION: 0x007B0D20
void PartyTactics::RegisterMessageHandlers()
{
    PartyTactics* self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_LoadPresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_SavePresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_DirtyPresetMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_SetBehaviourMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_RefreshTacticsDataMessage();
    self = (PartyTactics*)MessageRegistry::Get();
    self->RegisterHandler_ValidateActionMessage();
}

// From src/AI/0x007B1080_PartyTactics_Clone.cpp
// FUNCTION: 0x007B1080
SmartData::SmartObject* PartyTactics::Clone()
{
    return new PartyTactics(*this);
}


