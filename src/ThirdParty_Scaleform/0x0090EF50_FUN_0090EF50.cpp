// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxString.h"

// Decodes the next UTF-8 character from the cursor, advancing *offset.
// FUNCTION: 0x0090EF50
UInt32 GFxString::GetNextChar(const char** offset) const
{
    return GUTF8Util::DecodeNextChar(offset);
}
