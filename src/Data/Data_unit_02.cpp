#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <sstream>

// FUNCTION: 0x004893B0
void __cdecl ParseBoolFromWString(void *text, bool *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    static_cast<ECBase::ECString *>(text)->WriteTo(stream);
    stream >> *out;
}

// From src/Data/0x00489CB0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x00489460
void __cdecl FormatBoolToWString(bool *value, void *out)
{
    std::wstringstream stream;
    stream << static_cast<long>(*value);
    static_cast<ECBase::ECString *>(out)->Assign(stream.str().c_str());
}

template <> __declspec(noinline) inline bool SmartData::Attribute<bool, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

// FUNCTION: 0x00489CB0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    bool value = Get();
    FormatBoolToWString(&value, &result);
    return result;
}

void EmitAttributeBoolGetText(SmartData::Attribute<bool, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText();
}
