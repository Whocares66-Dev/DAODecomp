#include <StdWString.h>

#include "LocString.h"

namespace LocalisedString
{
LocString __cdecl ReadGFF4(const void *base, int offset);
LocString __cdecl ReadGFF4(const char *base, int offset);
} // namespace LocalisedString

// From src/Resources/0x0075BD30_LocalisedString_ReadGFF4.cpp
// FUNCTION: 0x0075BD30
LocString __cdecl LocalisedString::ReadGFF4(const void *base, volatile int offset)
{
    const char *data = static_cast<const char *>(base);
    LocString result;
    const int fieldOffset = offset;
    const unsigned int stringId = *reinterpret_cast<const unsigned int *>(data + fieldOffset);
    const int textOffset = *reinterpret_cast<const int *>(data + fieldOffset + 4);
    result.stringId = stringId;

    if (textOffset != 0)
    {
        const wchar_t *chars;
        switch (textOffset)
        {
        case -1:
            chars = L"";
            break;
        default:
            // The UTF-16 text follows a four-byte length.
            chars = reinterpret_cast<const wchar_t *>(data + textOffset + 4);
            break;
        }
        result.SetText(chars);
    }
    return result;
}

// From src/Resources/0x0075BE70_LocalisedString_ReadGFF4.cpp
// FUNCTION: 0x0075BE70
LocString __cdecl LocalisedString::ReadGFF4(const char *base, int offset)
{
    return LocalisedString::ReadGFF4(static_cast<const void *>(base), offset);
}
