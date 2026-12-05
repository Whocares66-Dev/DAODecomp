#include "PCH/DataPCH.h"
#include <sstream>
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"
#include "AbilityInstance.h"

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText();

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Get() const
    throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText();

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Get() const throw()
{
    return value;
}

// Folded with 0x00613AB0 in DAOrigins.exe (133B).
template <> ECBase::ECString SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    FormatUIntToWString(&value, &result);
    return result;
}

template <>
__declspec(noinline) inline AbilityInstance *SmartData::Attribute<AbilityInstance *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return value;
}

// From src/Data/0x004A1CA0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x004A1CA0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<AbilityInstance *,
                                                                  SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

// From src/Data/0x004B1BF0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x004B1BF0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned int value = Get();
    FormatUIntToWString(&value, &text);
    return text;
}

// From src/Data/0x00613AB0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x00613AB0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    FormatUIntToWString(&value, &result);
    return result;
}

template <>
__declspec(noinline) inline SmartData::SmartObject *SmartData::Attribute<SmartData::SmartObject *,
                                                                         SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return value;
}

// Folded with 0x004A1CA0 in DAOrigins.exe (125B).
template <> ECBase::ECString SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString((int)Get(), &result);
    return result;
}

void EmitFreeFunctionAttrGetTexts(void *p)
{
    static_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> *>(p)
        ->SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText();
    static_cast<SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> *>(p)
        ->SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText();
    static_cast<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> *>(p)
        ->SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();
}
