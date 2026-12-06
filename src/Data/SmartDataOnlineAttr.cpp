// Pure Bucket B SmartData cluster 0x004984E0..0x00498650 (2 fns, span 0x170).
#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"
#include <new>

// FUNCTION: 0x004984E0
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00498650
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    AbilityInstance *const &value) throw()
    : InternalStorage<AbilityInstance *>(value)
{
}

void EmitSmartDataOnlineAttr(void *p)
{
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_18;
        static_cast<EmitAttrT_18 *>(p)->EmitAttrT_18::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_22;
        new (p) EmitAttrT_22(*static_cast<AbilityInstance *const *>(0));
    }
}
