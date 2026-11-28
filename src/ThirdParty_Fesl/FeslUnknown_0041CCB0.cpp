#include "Fesl/FeslUnknown_0041CCB0.h"
#include <string.h>

extern const char *DAT_00BF1084;

namespace Fesl
{

// FUNCTION: 0x0041CCB0
FeslUnknown_0041CCB0::FeslUnknown_0041CCB0()
{
    if (!DAT_00BF1084)
        text[0] = 0;
    else
        strncpy(text, DAT_00BF1084, sizeof(text));
    unk20 = 0;
    unk24 = 0;
}

} // namespace Fesl
