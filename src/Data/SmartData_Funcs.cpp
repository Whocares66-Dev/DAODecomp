#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <sstream>

// From src/Data/0x0062BA50_SmartData_Attribute_operator.cpp
typedef SmartData::Attribute<struct AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    AbilityAttr;

// FUNCTION: 0x0062BA50
bool operator==(AbilityAttr& a, AbilityAttr& b)
{
    void* x = a.Get();
    void* y = b.Get();
    return x == y;
}

// From src/Data/0x0073B050_SmartData_ConvertBoolToString.cpp
namespace SmartData
{
// FUNCTION: 0x0073B050
void __cdecl ConvertBoolToString(const unsigned char* value, ECBase::ECString* outString)
{
    std::wstringstream ss;
    ss << (long)*value;
    outString->Assign(ss.str().c_str());
}
}
