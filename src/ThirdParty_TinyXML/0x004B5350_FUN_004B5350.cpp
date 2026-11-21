#include <string.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(strlen)

namespace NXU {

}

using NXU::TiXmlString;

// FUNCTION: 0x004B5350
void TiXmlString::operator=(const char* copy)
{
    size_t len = strlen(copy);
    append(copy, len);
}
