#include <sstream>
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"

void FormatUIntToWString(unsigned int *value, ECBase::ECString *out);

// From src/Data/0x005C7350_IntegerToECString.cpp
// FUNCTION: 0x005C7350
void IntegerToECString(int value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

// From src/Data/0x004B1BF0_SmartData_Attribute_GetText.cpp
// NONMATCHING: 5 bytes differ; mov edi, ecx and mov esi, [esp+0x28] swap after FormatUIntToWString moved to ContentManager.cpp
// FUNCTION: 0x004B1BF0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned int value = Get();
    FormatUIntToWString(&value, &text);
    return text;
}

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Get() const
    throw()
{
    return value;
}

// From src/Data/0x00613AB0_SmartData_Attribute_GetText.cpp
// NONMATCHING: 5 bytes differ; mov edi, ecx and mov esi, [esp+0x28] swap after FormatUIntToWString moved to ContentManager.cpp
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

void EmitFreeFunctionAttrGetTexts(void *p)
{
    static_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> *>(p)
        ->SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetText();
    static_cast<SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> *>(p)
        ->SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText();
    static_cast<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> *>(p)
        ->SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();
}
