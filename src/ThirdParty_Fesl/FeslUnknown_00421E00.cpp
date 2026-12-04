// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00421E00.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"

namespace Fesl
{

// FUNCTION: 0x00421E00
TagBufferReader *TagBufferReader::ReadUrl(TxnPacket *fields)
{
    owner = fields;
    unsigned char *out = value;
    const char *field = fields->Find("url");
    if (field)
        DirtySDK::TagFieldGetString(field, reinterpret_cast<char *>(out), sizeof(value), "");
    else
        out[0] = 0;
    return this;
}

} // namespace Fesl
