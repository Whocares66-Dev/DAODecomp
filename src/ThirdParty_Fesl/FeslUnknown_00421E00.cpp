#include "Fesl/FeslUnknown_00421E00.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"

extern const char DAT_00AE2BA0[];
extern unsigned char DAT_00ADFF52[];

namespace Fesl
{

// FUNCTION: 0x00421E00
FeslUnknown_00421E00 *FeslUnknown_00421E00::FUN_00421E00(FeslUnknown_0041F960 *fields)
{
    owner = fields;
    unsigned char *out = value;
    unsigned char *field = fields->FUN_0041FC40(DAT_00AE2BA0);
    if (field)
        DirtySDK::TagFieldGetString(field, out, sizeof(value), DAT_00ADFF52);
    else
        out[0] = 0;
    return this;
}

} // namespace Fesl

const char DAT_00AE2BA0[] = "url";
