// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

namespace Fesl
{

// FUNCTION: 0x0042B920
__int64 TagFieldReader::vf38(const char *key, __int64 fallback)
{
    char fullKey[128];
    _snprintf(fullKey, 0x80, "%s%s%s", prefix, key, suffix);
    return owner->GetNumber64(fullKey, fallback);
}

} // namespace Fesl
