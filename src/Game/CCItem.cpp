#include "dao_vc8_intrin.h"
#include <windows.h>
#include <new>
#include "CCItem.h"
#include "CCObject.h"
#include "CGameObject.h"
#include "CItem.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCParty.h"
#include "Inventory.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CRules.h"
#include "Clock.h"
#include "ObjectTimer.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Equipment.h"
#include "SlotItemLocation.h"
#include "ItemLocation.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CreatureProperty.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
#include "CScriptEvent.h"
#include "CResGFF.h"
#include "CResRef.h"
#include "ResRef.h"
#include "LocString.h"
#include "TlkString.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "GUI/GUIManager.h"
#include "MessageRegistry.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CAppearance.h"
#include "Resources.h"
#include "CExoGFF.h"
#include "ECFileAccess/Aliases.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "ECBase/ECDynArrayOps.h"

Messages::ClassInfo CCItem::s_classInfo = {-1, 0};

#define NOMINMAX

#ifdef GetClassInfo
#undef GetClassInfo
#endif

#ifdef RegisterClass
#undef RegisterClass
#endif

#ifdef GetObject
#undef GetObject
#endif

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern unsigned int g_inventoryFlags;

extern const unsigned char DAT_00B593FD;

extern "C" void __cdecl _invalid_parameter_noinfo();

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<SmartData::Attribute<int> > *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup>::GetValueAddress()
{
    return &this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned int> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetValueAddress()
{
    return &this->value;
}

// Defined in src/Data/Attribute.cpp; keeps VC8 from CSE-ing the two
// nameAttribute.GetValueAddress() calls in ReadFields.
template <> TlkString *SmartData::Attribute<TlkString>::GetValueAddress();

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator _Where,
                                                                                const int &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    const int saved = _Val;
    insert(_Where, (size_type)1, saved);
    return (begin() + _Off);
}

template <> inline __declspec(noinline) void std::vector<CCItem *>::push_back(CCItem *const &value)
{
    CCItem *saved = value;
    this->insert(this->end(), saved);
}

namespace
{

__forceinline void GetWearer(unsigned int id, CCCreature *&out)
{
    out = g_clientExoApp->GetCreatureById(id);
}

__forceinline bool HasRunes(ScriptVariableTable *table)
{
    if (!table)
        return false;
    int key[2] = {0, 13};
    return table->ForScript_GetLocalInt((const ScriptVariableKey *)key) != 0;
}

inline bool ItemMatchesWearer(CCItem *item, CCItem *self)
{
    return item->CGameObject_data.Get() == self->CGameObject_data.Get();
}

__forceinline float GetCreaturePropertyValue(CreatureProperties &props, unsigned int index)
{
    if (index < props.InlineSize() && *props.GetOrDefault(index) != 0)
        return (*props.GetProperty(index))->GetTotal();
    return 0.0f;
}

__forceinline void PushBackMatcher(EffectMatcherVector &matchers, EffectMatcher::Predicate fn, unsigned int id,
                                   bool flag)
{
    EffectMatcher m;
    m.fn = (void *)fn;
    m.arg = id;
    m.flag = flag;
    matchers.push_back(m);
}

__forceinline void AddSchemaField(Gff4::Template *schema, unsigned int id, int word)
{
    schema->AddField(id, Gff4::FieldType(word));
}

typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::NoMemberLookup> PropAttrOpaque;
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup> RuneAttrOpaque;

__forceinline ECBase::ECDynArray<SmartData::Attribute<int> > *GetPropArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup> &attr)
{
    return reinterpret_cast<PropAttrOpaque *>(&attr)->GetValueAddress();
}

__forceinline ECBase::ECDynArray<unsigned int> *GetRuneArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> &attr)
{
    return reinterpret_cast<RuneAttrOpaque *>(&attr)->GetValueAddress();
}

typedef SmartData::Attribute<int, SmartData::PointerMemberLookup> IntAttrOpaque;

__forceinline int GetIntAttrOpaque(SmartData::Attribute<int> &attr)
{
    return reinterpret_cast<IntAttrOpaque *>(&attr)->Get();
}

__forceinline void PushBackInt(ECBase::ECDynArray<int> &v, const int &val)
{
    if (v.InlineSize() < v.capacity())
    {
        int *p = v.RawLast();
        *p = val;
        v.RawLastRef() = p + 1;
    }
    else
    {
        v.insert(v.end(), val);
    }
}

} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage>
    RepairItemHandler;

template <> inline RepairItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_RepairItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage, &CCItem::HandleMessage>
    AttachRuneHandler;

template <> inline AttachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_AttachRuneToItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage>
    DetachRuneHandler;

template <> inline DetachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_DetachRuneFromItemMessage);
}

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PropertyArray;

struct PropertyArrayReserve : PropertyArray
{
    void ReserveIfLarger(unsigned int count);
};

__forceinline unsigned ReadDword(Gff4::BlockRef *source, unsigned id, unsigned initial, unsigned &storage)
{
    storage = initial;
    return source->GetRawDword(id, &storage);
}

__forceinline bool ReadByte(Gff4::BlockRef *source, unsigned id, unsigned initial, unsigned &storage)
{
    storage = initial;
    unsigned char *byte = reinterpret_cast<unsigned char *>(&storage);
    *byte = source->GetUInt8(id, byte) != 0;
    return *reinterpret_cast<bool *>(&storage);
}

__forceinline CResRef MakeResRef(const ECBase::ECString *name)
{
    return CResRef(*name);
}

__forceinline CCItem *CreateItemFromTemplate(const CResRef &rr, const ECBase::ECString &empty)
{
    return CCItem::CreateFromTemplate((void *)&rr, (void *)&empty);
}

// FUNCTION: 0x006A4440
unsigned char CCItem::IsDroppableByte(CCItem *item)
{
    return item->droppable;
}

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x00755EB0
template <> void ECBase::ECDynArray<SmartData::Attribute<int> >::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// 0x007572D0 CCItem::ReadFields left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

// 0x00758340 CCItem::LoadFromStruct left standalone: address library misnames
// 0x00756510 as std::vector::ReserveIfLarger.

struct ItemInventoryFlagsGuard
{
    unsigned int saved;
    __forceinline ItemInventoryFlagsGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~ItemInventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

// 0x007A83C0 CCItem::AddReservationIfAbsent left standalone: genuine
// TU-boundary COMDAT mismatch (in its original TU at 0x007A8xxx,
// std::vector<unsigned int>::push_back folded to 0x006F1340, whereas in
// CCItem.cpp's TU std::vector<unsigned int>::push_back is 0x0049D170).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
