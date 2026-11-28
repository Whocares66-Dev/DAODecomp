#include "Fesl/FeslUnknown_0041CCB0.h"
#include <string.h>

extern const char *DAT_00BF1084;

namespace Fesl
{

// FUNCTION: 0x0041CCB0
FeslUnknown_0041CCB0::FeslUnknown_0041CCB0()
{
    if (!DAT_00BF1084)
        type[0] = 0;
    else
        strncpy(type, DAT_00BF1084, sizeof(type));
    id = 0;
}

} // namespace Fesl
