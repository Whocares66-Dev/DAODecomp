#pragma once
// Convert: free functions (no this, no vftable, no RTTI), cdecl; signatures
// from the matched definitions (src/*/0x006F4D90, 0x006F4E40).
#include "ECBase/ECString.h"

namespace Convert
{
void StringToUint16(const ECBase::ECString &text,
                    unsigned short *value); // 0x006F4D90
void Uint16ToString(unsigned short *value,
                    ECBase::ECString *outString); // 0x006F4E40
} // namespace Convert
