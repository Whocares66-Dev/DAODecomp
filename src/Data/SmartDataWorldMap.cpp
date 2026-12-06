#include "PCH/DataPCH.h"
#include "CCCreature.h"
#include "MapObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"
#include <new>

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> CreatureAttribute;

template <>
__declspec(noinline) inline MapObject *SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

// FUNCTION: 0x007004F0
template <>
inline __declspec(noinline) SmartData::Attribute<
    MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(MapObject *const &value) throw()
    : InternalStorage<MapObject *>(value)
{
}

// FUNCTION: 0x00700530
template <> inline __declspec(noinline) SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00700590
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<CCCreature *,
                                                              SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x007005B0
template <>
inline __declspec(noinline) int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return static_cast<SmartData::SmartObject *>(value)->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x007005D0
template <> inline __declspec(noinline) void *CreatureAttribute::GetOwner()
{
    CCCreature *creature = value;
    if (creature != 0)
    {
        return static_cast<SmartObject *>(creature)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x007017D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute &other) throw()
    : InternalStorage<MapObject *>(other.value)
{
}

void EmitSmartDataWorldMapSpecializations(void *p)
{
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> EmitAttrT_292;
        static_cast<EmitAttrT_292 *>(p)->EmitAttrT_292::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_293;
        static_cast<EmitAttrT_293 *>(p)->EmitAttrT_293::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_294;
        static_cast<EmitAttrT_294 *>(p)->EmitAttrT_294::GetMemberCount();
    }
    {
        typedef CreatureAttribute EmitAttrT_295;
        static_cast<EmitAttrT_295 *>(p)->EmitAttrT_295::GetOwner();
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_18;
        new (p) EmitAttrT_18(*static_cast<MapObject *const *>(0));
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_19;
        new (p) EmitAttrT_19(*static_cast<const EmitAttrT_19 *>(0));
    }
}
