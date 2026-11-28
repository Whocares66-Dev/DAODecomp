#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <sstream>

// From src/Data/0x00489CB0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x00489460
void __cdecl FormatBoolToWString(bool *value, void *out)
{
    std::wstringstream stream;
    stream << static_cast<long>(*value);
    static_cast<ECBase::ECString *>(out)->Assign(stream.str().c_str());
}

template <> __declspec(noinline) inline bool SmartData::Attribute<bool, SmartData::NoMemberLookup>::Get() throw()
{
    return value;
}

// FUNCTION: 0x00489CB0
template <> ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    bool value = Get();
    FormatBoolToWString(&value, &result);
    return result;
}
