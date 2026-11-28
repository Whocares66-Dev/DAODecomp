#include "Fesl/FeslUnknown_00421930.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include "Fesl/FeslUnknown_00421B90.h"

namespace Fesl
{

// FUNCTION: 0x00421930
FeslUnknown_00421930 *FeslUnknown_00421930::FUN_00421930(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40("countryList.[]"));
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00425C30
bool FeslUnknown_00421930::FUN_00425C30(FeslUnknown_00421B90 *record)
{
    bool result = record->FUN_00421B90(owner, index);
    if (!result)
        return result;
    ++index;
    return true;
}

} // namespace Fesl
