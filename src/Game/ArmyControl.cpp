// The original translation unit of the object 0x006FC3C0..0x006FE200 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ArmyControl.h"
#include <string.h>
#include <vector>
#include "ArmyInfo.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "C2DASource.h"
#include "CScriptEvent.h"
#include "Core/Vector.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "UsePlotActionMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <string>

Messages::ClassInfo ArmyControl::s_classInfo = {-1, 0};

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// 0x006FC420: the army list's element access, out of line in the exe
template __declspec(noinline) ArmyInfo *const &ECBase::ECDynArray<ArmyInfo *>::operator[](unsigned int n) const;

// Out of line in the exe (0x00478290, one folded body), its body visible to
// this unit.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<ArmyControl, UsePlotActionMessage, &ArmyControl::HandleMessage>
    UsePlotActionHandler;

template <> inline UsePlotActionHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&ArmyControl::HandleMessage_UsePlotActionMessage);
}

static __forceinline void RegisterNamedMember(ArmyControl *self, const ECBase::ECString &name,
                                              SmartData::IAttribute *attr)
{
    unsigned int h = Crc32Wide(name.c_str(), (int)name.size());
    static_cast<SmartData::IAttribute *>(self)->AddMember(h, attr);
    static_cast<SmartData::IAttribute *>(self)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute *>(&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name));
    tm->ClearObject(hash);
}

static __forceinline void AddSaveField(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

// The army list as the exe's folded pointer-array bodies see it: the count and
// the search are the out-of-line <unsigned int> instantiations (0x0067D390,
// 0x008663A0), one body for every 4-byte element.
static __forceinline unsigned int ArmyListCount(ECBase::ECDynArray<ArmyInfo *> *list)
{
    return reinterpret_cast<std::vector<unsigned int> *>(list)->size();
}

static __forceinline bool ArmyListContains(ECBase::ECDynArray<ArmyInfo *> *list, ArmyInfo **value)
{
    return reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(list)->VectorContains(
        *reinterpret_cast<unsigned int *>(value));
}

static __forceinline unsigned int ArmyListInlineCount(const ECBase::ECDynArray<ArmyInfo *> *list)
{
    return list->RawFirst() ? (unsigned int)(list->RawLast() - list->RawFirst()) : 0;
}

static __forceinline ArmyInfo *&ArmyListAt(ECBase::ECDynArray<ArmyInfo *> *list, unsigned int i)
{
    if (i < ArmyListInlineCount(list))
    {
        ArmyInfo **const *p = &list->RawFirstRef();
        return (*p)[i];
    }
    return ECBase::ECDynArray<ArmyInfo *>::s_default;
}

struct SaveTemplate : Gff4::Template
{
    Gff4::Template *get()
    {
        return this;
    }
    SaveTemplate(unsigned int k) : Gff4::Template(k)
    {
    }
};

__forceinline void AddFieldInline(SaveTemplate &local, unsigned int id, unsigned int v)
{
    local.get()->AddField(id, Gff4::FieldType(v));
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x006FC3C0
inline __declspec(noinline) Messages::ClassInfo *ArmyControl::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x006FC450
void ArmyControl::ForScript_SetPlotActionsEnabled(bool value)
{
    *enabled.GetValueAddress() = value;
    enabled.NotifyObservers();
}

// FUNCTION: 0x006FC480
bool ArmyControl::HandleMessage_UsePlotActionMessage(const UsePlotActionMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetControlledCreature();
    if (creature != 0)
    {
        ArmyInfo *info = (*armies.GetValueAddress())[message.plotActionIndex];
        if (info != 0)
        {
            int id = info->armyId.Get();
            unsigned int areaId = creature->areaId;
            CScriptEvent *ev = new CScriptEvent();
            ev->creator = creature->CGameObject_data.Get();
            ev->SetInteger(0, id);
            ev->type = 0x44;
            g_clientExoApp->aiMaster->DeliverNow(areaId, areaId, 10, ev);
        }
    }
    return true;
}

// From src/Game/0x006FC580_ArmyInfo_ArmyInfo.cpp
// FUNCTION: 0x006FC580
ArmyInfo::~ArmyInfo()
{
}

// From src/Game/0x006FC680_ArmyInfo_WriteToSave.cpp
// FUNCTION: 0x006FC680
void ArmyInfo::WriteToSave(void *saveStruct)
{
    Gff4::BlockRef *blk = static_cast<Gff4::BlockRef *>(saveStruct);
    if (*(int *)saveStruct != 0)
    {
        saveStruct = (void *)(unsigned int)(unsigned short)armyId.Get();
        blk->SetUInt16(0x41cc, (unsigned short *)&saveStruct);
        saveStruct = (void *)(unsigned int)(unsigned short)state.Get();
        blk->SetUInt16(0x41cd, (unsigned short *)&saveStruct);
        saveStruct = (void *)health.Get();
        blk->SetInt32(0x41ce, &saveStruct);
        if (blk->HasField(0x41cf))
        {
            *(unsigned char *)&saveStruct = updated.Get();
            blk->SetInt8(0x41cf, (char *)&saveStruct);
        }
    }
}

// FUNCTION: 0x006FC730
void ArmyControl::RegisterHandler_UsePlotActionMessage()
{
    UsePlotActionHandler *h = new UsePlotActionHandler();
    if ((UsePlotActionMessage::GetType::s_guard & 1) == 0)
    {
        UsePlotActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UsePlotActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(ArmyControl::StaticClassInfo(),
                                                        &UsePlotActionMessage::s_classInfo, h);
}

// ArmyControl::UpdateCooldowns (0x006FC7B0) stays in
// src/Game/0x006FC7B0_ArmyControl_UpdateCooldowns.cpp: it assigns ArmyInfo's
// event string (std::wstring in ArmyInfo.h) to CScriptEvent's ECString through
// ECString's operator= (0x004C2AB0); it matches only once ArmyInfo.h declares
// that member as ECBase::ECString.

// FUNCTION: 0x006FC7B0
int ArmyControl::UpdateCooldowns(float dt)
{
    CClientExoApp *app = g_clientExoApp;
    if (!app->pausedFlag.Get())
    {
        ECBase::ECDynArray<ArmyInfo *> *v = armies.GetValueAddress();
        CCCreature *c = app->GetControlledCreature();
        if (c)
        {
            for (unsigned i = 0; i < ArmyListCount(v); ++i)
            {
                float t = (*v)[i]->cooldownTime.Get();
                if (t > 0.0f)
                {
                    ArmyInfo *info = (*v)[i];
                    double remaining = (double)t - dt;
                    t = 0.0f < remaining ? remaining : 0.0f;
                    (*v)[i]->cooldownTime.Set(t);
                    (*v)[i]->cooldownPercent.Set(t / (*v)[i]->cooldownTotal);
                    if (!t)
                    {
                        CScriptEvent *ev = new CScriptEvent;
                        ev->creator = c->CGameObject_data.Get();
                        ev->type = (*v)[i]->eventType;
                        ev->SetInteger(0, (*v)[i]->armyId.Get());
                        if (info->eventString.size() != 0)
                            ev->ownScript = info->eventString;
                        g_clientExoApp->aiMaster->DeliverNow(info->eventSource, info->eventTarget, 10, ev);
                    }
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x006FCA50
ArmyInfo *ArmyControl::FindArmyInfoById(unsigned int id)
{
    ArmyInfo *result = 0;
    for (unsigned int i = 0; i < armyInfos.size(); ++i)
    {
        if (armyInfos[i]->armyId.Get() == id)
        {
            result = armyInfos[i];
        }
    }
    return result;
}

// FUNCTION: 0x006FCAD0
ArmyInfo *ArmyControl::LookupArmyInfo(unsigned int id)
{
    return FindArmyInfoById(id);
}

// FUNCTION: 0x006FCAE0
void ArmyControl::WriteToSave(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    if (*(int *)blk != 0)
    {
        Gff4::BlockRef list;
        blk->GetStructListField(&list, 0x41cb);
        if (list.block != 0)
        {
            unsigned int count = armyInfos.size();
            list.ResizeList(count);
            for (unsigned int index = 0; index < count; ++index)
            {
                Gff4::BlockRef elem;
                list.GetStructListElement(&elem, index);
                armyInfos[index]->WriteToSave(&elem);
            }
        }
        unsigned short v = enabled.Get();
        blk->SetUInt16(0x41c9, &v);
        v = (unsigned short)actionSet.Get();
        blk->SetUInt16(0x41ca, &v);
    }
}

unsigned int Crc32Wide(const void *data, int length);

static __forceinline unsigned int RegisterArmyMember(SmartData::IAttribute *object, const ECBase::ECString &name,
                                                     SmartData::IAttribute *member)
{
    unsigned int key = Crc32Wide(name.c_str(), name.size());
    object->AddMember(key, member);
    object->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
    return key;
}

// FUNCTION: 0x006FCBD0
ArmyInfo::ArmyInfo(int armyId_, int actionSet_)
    : actionSet(actionSet_), armyId(armyId_), state(0), health(-1), updated(false), cooldownTime(0.0f),
      cooldownPercent(0.0f)
{
    actionSet_ = RegisterArmyMember(this, L"ArmyId", &armyId);
    RegisterArmyMember(this, L"State", &state);
    RegisterArmyMember(this, L"Health", &health);
    RegisterArmyMember(this, L"Updated", &updated);
    RegisterArmyMember(this, L"CooldownTime", &cooldownTime);
    RegisterArmyMember(this, L"CooldownPercent", &cooldownPercent);
}

// FUNCTION: 0x006FCF30
void ArmyControl::RegisterMessageHandlers()
{
    ArmyControl *self = reinterpret_cast<ArmyControl *>(MessageRegistry::Get());
    self->RegisterHandler_UsePlotActionMessage();
}

// FUNCTION: 0x006FCF40
void ArmyControl::ForScript_SetPlotActionCooldown(unsigned int id, float cooldown, int eventType, int eventSource,
                                                  int eventTarget, ECBase::ECString eventString)
{
    ArmyInfo *info = LookupArmyInfo(id);
    float zero = 0.0f;
    if (info != 0 && cooldown >= zero)
    {
        info->cooldownTotal = cooldown;
        info->cooldownTime.Set(cooldown);
        info->cooldownPercent.Set(1.0f);
        info->eventType = eventType;
        info->eventSource = eventSource;
        info->eventTarget = eventTarget;
        info->eventString = eventString;
    }
}

// FUNCTION: 0x006FD020
unsigned int ArmyControl::ForScript_GetPlotActionState(unsigned int id)
{
    unsigned int result = 0;
    ArmyInfo *info = FindArmyInfoById(id);
    if (info != 0)
    {
        result = info->state.Get();
    }
    return result;
}

// FUNCTION: 0x006FD050
void ArmyControl::ForScript_SetPlotActionCount(unsigned int id, unsigned int count)
{
    ArmyInfo *info = LookupArmyInfo(id);
    if (info)
    {
        *info->health.GetValueAddress() = count;
        info->health.NotifyObservers();
    }
}

// FUNCTION: 0x006FD080
int ArmyControl::ForScript_GetPlotActionCount(unsigned int id)
{
    int result = 0;
    ArmyInfo *info = FindArmyInfoById(id);
    if (info != 0)
    {
        result = info->health.Get();
    }
    return result;
}

// FUNCTION: 0x006FD0B0
void ArmyInfo::ReadFromSave(void *saveStruct)
{
    Gff4::BlockRef *block = (Gff4::BlockRef *)saveStruct;
    register int zero = 0;
    if (block->block != 0)
    {
        saveStruct = (void *)zero;
        unsigned int stateValue = block->GetUInt16(0x41cd, (short *)&saveStruct);
        volatile int *__restrict statePtr = state.GetValueAddress();
        *statePtr = stateValue;
        saveStruct = (void *)zero;
        unsigned int healthValue = block->GetRawDword(0x41ce, (unsigned int *)&saveStruct);
        *health.GetValueAddress() = healthValue;
        if (block->HasField(0x41cf))
        {
            *(unsigned char *)&saveStruct = zero;
            updated.Set(block->GetUInt8(0x41cf, (unsigned char *)&saveStruct) != 0);
        }
    }
}

// FUNCTION: 0x006FD150
void ArmyControl::ForScript_SetPlotActionState(unsigned int id, int value)
{
    ArmyInfo *army = LookupArmyInfo(id);
    ArmyInfo *local = army;
    if (army == 0)
    {
        return;
    }
    int state = army->state.Get();
    *army->state.GetValueAddress() = value;
    army->state.NotifyObservers();
    if ((state == 0 || state == 2) && value == 1)
    {
        *army->updated.GetValueAddress() = true;
        army->updated.NotifyObservers();
        if (state != 0)
        {
            return;
        }
    }
    else if (value == 0)
    {
        SmartData::IAttribute *self = &armies;
        ECBase::ECDynArray<ArmyInfo *> *vec = armies.GetValueAddress();
        if (!ArmyListContains(vec, &local))
        {
            return;
        }
        unsigned int i = 0;
        if (ArmyListCount(vec) <= 0u)
        {
            return;
        }
        while (true)
        {
            ArmyInfo **entry = &ArmyListAt(vec, i);
            if ((unsigned int)(*entry)->armyId.Get() == id)
            {
                break;
            }
            i++;
            if (i >= ArmyListCount(vec))
            {
                return;
            }
        }
        ArmyListAt(vec, i) = defaultArmyInfo;
        self->NotifyObservers();
        return;
    }
    if (state != 0)
    {
        return;
    }
    SmartData::IAttribute *self = &armies;
    ECBase::ECDynArray<ArmyInfo *> *vec = armies.GetValueAddress();
    if (ArmyListContains(vec, &local))
    {
        return;
    }
    if (ArmyListCount(vec) <= 0u)
    {
        return;
    }
    unsigned int i = 0;
    while (true)
    {
        if (ArmyListAt(vec, i) == defaultArmyInfo)
        {
            break;
        }
        i++;
        if (i >= ArmyListCount(vec))
        {
            return;
        }
    }
    const_cast<ArmyInfo *&>((*static_cast<const ECBase::ECDynArray<ArmyInfo *> *>(vec))[i]) = army;
    self->NotifyObservers();
}

// FUNCTION: 0x006FD580
ArmyControl::ArmyControl()
    : armyInfos(0), armies(ECBase::ECDynArray<ArmyInfo *>(0)), actionSet(0), enabled(true), newActionSet(false)
{
    defaultArmyInfo = 0;
    RegisterNamedMember(this, L"Armies", &armies);
    RegisterNamedMember(this, L"Enabled", &enabled);
    RegisterNamedMember(this, L"ActionSet", &actionSet);
    RegisterNamedMember(this, L"NewActionSet", &newActionSet);
    SmartData::TokenManager::Get()->RegisterToken(L"ArmyControl", this);
    defaultArmyInfo = new ArmyInfo(0, 0);
}

// FUNCTION: 0x006FD8B0
inline Messages::ClassInfo *ArmyControl::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006FD8C0
inline void ArmyControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        ArmyControl::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006FD960
ArmyControl::ArmyControl(const ArmyControl &other)
    : SmartData::SmartObject(other), armyInfos(other.armyInfos), armies(other.armies), actionSet(other.actionSet),
      enabled(other.enabled), newActionSet(other.newActionSet)
{
    defaultArmyInfo = other.defaultArmyInfo;
}

// FUNCTION: 0x006FDA30
void ArmyControl::LoadArmyInfosFromGda()
{
    RegisterClass();
    C2DASource *table = g_rules->gdaStore->FindTable(0x8e);
    if (table != 0)
    {
        int count;
        int initialCount = table->vf14();
        *(volatile int *)&count = initialCount;
        int row = 0;
        if (initialCount > 0)
        {
            int id;
            int set;
            do
            {
                bool both = table->GetIntByRowIndex(row, 0x66fbc936, &id);
                both &= table->GetIntByRowIndex(row, 0x16a3cb96, &set);
                if (both && id != 0 && set != 0)
                {
                    armyInfos.push_back(new ArmyInfo(id, set));
                }
                ++row;
            } while (row < count);
        }
    }
}

// FUNCTION: 0x006FDB40
void ArmyControl::ForScript_SetPlotActionSet(int value)
{
    *actionSet.GetValueAddress() = value;
    actionSet.NotifyObservers();
    if (value == 0)
    {
        armies.GetValueAddress()->Clear(false);
        return;
    }
    newActionSet.Set(true);
    ECBase::ECDynArray<ArmyInfo *> *list = armies.GetValueAddress();
    list->Clear(false);
    for (unsigned i = 0; i < armyInfos.size(); ++i)
    {
        if (armyInfos[i]->state.Get() && armyInfos[i]->actionSet == (unsigned int)value)
            list->push_back(armyInfos[i]);
    }
    for (unsigned i = list->size(); i < 5; ++i)
        list->push_back(defaultArmyInfo);
    armies.NotifyObservers();
}

// FUNCTION: 0x006FDCF0
void ArmyControl::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    Gff4::BlockRef list;
    int tmp[3];
    Gff4::BlockRef cur;
    ArmyInfo *info;
    if (saveStruct->block != 0)
    {
        saveStruct->GetStructListField(&list, 0x41cb);
        if (list.block != 0)
        {
            cur.block = 0;
            cur.blockOffset = 0;
            cur.offset = 0;
            unsigned int count = list.GetListCount();
            for (unsigned int index = 0; index < count; index++)
            {
                Gff4::BlockRef *elem = (Gff4::BlockRef *)list.GetStructListElement(tmp, index);
                cur = *elem;
                if (cur.block != 0)
                {
                    int d = 0;
                    unsigned int id = cur.GetUInt16(0x41cc, (short *)&d);
                    info = LookupArmyInfo(id);
                    if (info != 0)
                    {
                        info->ReadFromSave(&cur);
                    }
                }
            }
        }
        bool value;
        {
            int d = 0;
            value = saveStruct->GetUInt8(0x41c9, (unsigned char *)&d) != 0;
        }
        *enabled.GetValueAddress() = value;
        unsigned int set;
        {
            int d = 0;
            set = saveStruct->GetUInt8(0x41ca, (unsigned char *)&d);
        }
        ForScript_SetPlotActionSet(set);
    }
}

// From src/Game/0x006FDE00_ArmyInfo_DefineSaveStruct.cpp
// FUNCTION: 0x006FDE00
void *ArmyInfo::DefineSaveStruct(void *a)
{
    SaveTemplate local(0x49415450);
    AddFieldInline(local, 0x41cc, 2);
    AddFieldInline(local, 0x41cd, 2);
    AddFieldInline(local, 0x41ce, 5);
    AddFieldInline(local, 0x41cf, 1);
    return (void *)((Gff4::RootedFile *)a)->AddTemplate(&local);
}

// FUNCTION: 0x006FDF60
SmartData::SmartObject *ArmyControl::Clone()
{
    return new ArmyControl(*this);
}

// FUNCTION: 0x006FDFD0
ArmyControl::~ArmyControl()
{
    ClearTokenObject(L"ArmyControl");
    ForScript_SetPlotActionSet(0);
    armyInfos.DestroyAll(0);
    if (defaultArmyInfo != 0)
    {
        delete defaultArmyInfo;
        defaultArmyInfo = 0;
    }
}

// FUNCTION: 0x006FE100
unsigned int __cdecl ArmyControl::SaveSchema(Gff4::RootedFile *builder)
{
    void *v = ArmyInfo::DefineSaveStruct(builder);
    Gff4::Template local(0x41415450);
    AddSaveField(local, 0x41c9, 2);
    AddSaveField(local, 0x41ca, 2);
    AddSaveField(local, 0x41cb, (unsigned int)v | 0xc0000000);
    return builder->AddTemplate(&local);
}

// FUNCTION: 0x006FC420 ECBase::ECDynArray<ArmyInfo *>::operator[]

// FUNCTION: 0x006FD350 SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006FD3D0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(
    ECBase::ECDynArray<ArmyInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006FD450
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> >::GetValue()
{
    ArmyInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006FD490 SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006FD4B0 SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006FD500 SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006FD8E0 SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
