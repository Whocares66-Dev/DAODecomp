#include <StdWString.h>

class LocString
{
  public:
    LocString();
    ~LocString();
    void SetText(const ECBase::ECString &text);

    unsigned char resolved;
    unsigned char pad1[3];
    unsigned int stringId;
    char pad8[0x20];
};

namespace LocalisedString
{
LocString __cdecl ReadGFF4(const void *base, int offset);
}

void *__cdecl FUN_0075BD30(void *out, const void *base, int offset);

namespace LocalisedString
{
void *__cdecl ReadGFF4(void *out, const void *base, int offset);
}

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
void *__cdecl LocalisedString::ReadGFF4(void *out, const void *base, int offset)
{
    volatile int unused = 0;
    FUN_0075BD30(out, base, offset);
    return out;
}
