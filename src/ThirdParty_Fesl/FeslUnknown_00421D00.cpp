#include "Fesl/FeslUnknown_00421D00.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"

namespace Fesl
{

// FUNCTION: 0x00421D00
FeslUnknown_00421D00* FeslUnknown_00421D00::FUN_00421D00(FeslUnknown_0041F960* fields)
{
    count = 0;
    owner = fields;
    const char* value = reinterpret_cast<const char*>(fields->FUN_0041FC40("userInfo.[]"));
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    return this;
}

} // namespace Fesl
