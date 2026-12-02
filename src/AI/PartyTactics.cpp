// The original translation unit of the object 0x007AC3E0..0x007AC480 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

// FUNCTION: 0x007AC3E0
DAO_IMPLEMENT_CLASS_INFO(PartyTactics, SmartData::SmartObject::StaticClassInfo())

static __forceinline const unsigned &PartyPoolMemberAt(const ECBase::ECDynArray<unsigned> &pool, unsigned index)
{
    const unsigned *first = pool.RawFirst();
    if (!first || index >= pool.InlineSize())
        return ECBase::ECDynArray<unsigned>::s_default;
    _ReadWriteBarrier();
    return first[index];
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
