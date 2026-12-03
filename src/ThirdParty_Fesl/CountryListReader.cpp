// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CountryListReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include "Fesl/CountryRecord.h"

namespace Fesl
{
// FUNCTION: 0x00421930
CountryListReader *CountryListReader::Init(TxnPacket *fields)
{
    owner = fields;
    const char *value = reinterpret_cast<const char *>(fields->Find("countryList.[]"));
    count = value ? DirtySDK::TagFieldGetNumber(value, 0) : 0;
    index = 0;
    return this;
}

// FUNCTION: 0x00425C30
bool CountryListReader::ReadNext(CountryRecord *record)
{
    bool result = record->ReadFromPacket(owner, index);
    if (!result)
        return result;
    ++index;
    return true;
}
} // namespace Fesl
