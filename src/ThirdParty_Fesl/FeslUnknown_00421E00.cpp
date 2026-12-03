// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00421E00.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"

extern const char DAT_00AE2BA0[];

namespace Fesl
{

// FUNCTION: 0x00421E00
FeslUnknown_00421E00 *FeslUnknown_00421E00::FUN_00421E00(TxnPacket *fields)
{
    owner = fields;
    unsigned char *out = value;
    unsigned char *field = fields->FUN_0041FC40(DAT_00AE2BA0);
    if (field)
        DirtySDK::TagFieldGetString(field, out, sizeof(value), (unsigned char *)"");
    else
        out[0] = 0;
    return this;
}

} // namespace Fesl

const char DAT_00AE2BA0[] = "url";
