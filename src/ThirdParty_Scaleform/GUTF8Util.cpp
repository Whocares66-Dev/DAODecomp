// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GUTF8Util: encoding and decoding of UTF-8 text.
#include "GUTF8Util.h"

// Bytes the UTF-8 form of a code point takes (0 for values UTF-8 cannot hold).
// FUNCTION: 0x0090E750
int GUTF8Util::GetEncodeCharSize(UInt32 codePoint)
{
    if (codePoint <= 0x7F)
        return 1;
    else if (codePoint <= 0x7FF)
        return 2;
    else if (codePoint <= 0xFFFF)
        return 3;
    else if (codePoint <= 0x1FFFFF)
        return 4;
    else if (codePoint <= 0x3FFFFFF)
        return 5;
    else if (codePoint <= 0x7FFFFFFF)
        return 6;
    else
        return 0;
}

#define REPLACEMENT_CHAR 0xFFFD

// Takes the payload bits of the lead byte.
#define LEAD_BITS(mask, shift) codePoint = (lead & (mask)) << (shift);

// Takes one continuation byte: stops at the terminator without consuming it,
// rejects a byte that does not continue.
#define TRAIL_BITS(shift)                                                                                              \
    lead = **cursor;                                                                                                   \
    if (lead == 0)                                                                                                     \
        return 0;                                                                                                      \
    if ((lead & 0xC0) != 0x80)                                                                                         \
        return REPLACEMENT_CHAR;                                                                                       \
    (*cursor)++;                                                                                                       \
    codePoint |= (lead & 0x3F) << (shift);

// Reads the character at *cursor and moves past it; 0 at the end of the text,
// U+FFFD for malformed input.
// FUNCTION: 0x0090E7B0
UInt32 GUTF8Util::DecodeNextChar(const char **cursor)
{
    UInt32 codePoint;
    char lead = **cursor;
    if (lead == 0)
        return 0;
    (*cursor)++;

    if ((lead & 0x80) == 0)
        return (UInt32)lead;

    if ((lead & 0xE0) == 0xC0)
    {
        LEAD_BITS(0x1F, 6);
        TRAIL_BITS(0);
        if (codePoint < 0x80)
            return REPLACEMENT_CHAR;
        return codePoint;
    }
    else if ((lead & 0xF0) == 0xE0)
    {
        LEAD_BITS(0x0F, 12);
        TRAIL_BITS(6);
        TRAIL_BITS(0);
        if (codePoint < 0x800)
            return REPLACEMENT_CHAR;
        if (codePoint >= 0xD800 && codePoint <= 0xDFFF)
            return REPLACEMENT_CHAR;
        if (codePoint == 0xFFFE || codePoint == 0xFFFF)
            return REPLACEMENT_CHAR;
        return codePoint;
    }
    else if ((lead & 0xF8) == 0xF0)
    {
        LEAD_BITS(0x07, 18);
        TRAIL_BITS(12);
        TRAIL_BITS(6);
        TRAIL_BITS(0);
        if (codePoint < 0x10000)
            return REPLACEMENT_CHAR;
        return codePoint;
    }
    else if ((lead & 0xFC) == 0xF8)
    {
        LEAD_BITS(0x03, 24);
        TRAIL_BITS(18);
        TRAIL_BITS(12);
        TRAIL_BITS(6);
        TRAIL_BITS(0);
        if (codePoint < 0x200000)
            return REPLACEMENT_CHAR;
        return codePoint;
    }
    else if ((lead & 0xFE) == 0xFC)
    {
        LEAD_BITS(0x01, 30);
        TRAIL_BITS(24);
        TRAIL_BITS(18);
        TRAIL_BITS(12);
        TRAIL_BITS(6);
        TRAIL_BITS(0);
        if (codePoint < 0x4000000)
            return REPLACEMENT_CHAR;
        return codePoint;
    }
    else
    {
        return REPLACEMENT_CHAR;
    }
}

// Writes the UTF-8 form of a code point at out[*offset] and advances *offset.
// FUNCTION: 0x0090EA90
void GUTF8Util::EncodeChar(char *out, SPInt *offset, UInt32 codePoint)
{
    if (codePoint <= 0x7F)
    {
        out[(*offset)++] = (char)codePoint;
    }
    else if (codePoint <= 0x7FF)
    {
        out[(*offset)++] = 0xC0 | (char)(codePoint >> 6);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 0) & 0x3F);
    }
    else if (codePoint <= 0xFFFF)
    {
        out[(*offset)++] = 0xE0 | (char)(codePoint >> 12);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 6) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 0) & 0x3F);
    }
    else if (codePoint <= 0x1FFFFF)
    {
        out[(*offset)++] = 0xF0 | (char)(codePoint >> 18);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 12) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 6) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 0) & 0x3F);
    }
    else if (codePoint <= 0x3FFFFFF)
    {
        out[(*offset)++] = 0xF8 | (char)(codePoint >> 24);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 18) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 12) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 6) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 0) & 0x3F);
    }
    else if (codePoint <= 0x7FFFFFFF)
    {
        out[(*offset)++] = 0xFC | (char)(codePoint >> 30);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 24) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 18) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 12) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 6) & 0x3F);
        out[(*offset)++] = 0x80 | (char)((codePoint >> 0) & 0x3F);
    }
}

// Bytes the UTF-8 form of a wide string takes, up to charCount characters or
// its terminator.
// FUNCTION: 0x0090EBC0
SPInt GUTF8Util::GetEncodeStringSize(const wchar_t *wide, SPInt charCount)
{
    SPInt bytes = 0;
    if (charCount != -1)
        for (int i = 0; i < charCount; i++)
        {
            if (wide[i] == 0)
                return bytes;
            bytes += GetEncodeCharSize(wide[i]);
        }
    else
        for (int i = 0;; i++)
        {
            if (wide[i] == 0)
                return bytes;
            bytes += GetEncodeCharSize(wide[i]);
        }
    return bytes;
}

// Writes a wide string as terminated UTF-8, up to charCount characters or its
// terminator.
// FUNCTION: 0x0090EC30
void GUTF8Util::EncodeString(char *out, const wchar_t *wide, SPInt charCount)
{
    SPInt offset = 0;
    if (charCount != -1)
        for (int i = 0; i < charCount; i++)
        {
            if (wide[i] == 0)
                break;
            EncodeChar(out, &offset, wide[i]);
        }
    else
        for (int i = 0;; i++)
        {
            if (wide[i] == 0)
                break;
            EncodeChar(out, &offset, wide[i]);
        }
    out[offset] = 0;
}

// Writes UTF-8 text as a terminated wide string; characters beyond U+FFFE
// become U+FFFD.
// FUNCTION: 0x0090ED00
void GUTF8Util::DecodeString(wchar_t *out, const char *text, SPInt byteCount)
{
    if (byteCount == -1)
    {
        UInt32 ch = DecodeNextChar(&text);
        while (ch)
        {
            if (ch >= 0xFFFF)
                ch = 0xFFFD;
            *out++ = wchar_t(ch);
            ch = DecodeNextChar(&text);
        }
    }
    else
    {
        while (byteCount > 0)
        {
            UInt32 ch = DecodeNextChar(&text);
            byteCount--;
            if (ch == 0)
                break;
            if (ch >= 0xFFFF)
                ch = 0xFFFD;
            *out++ = wchar_t(ch);
        }
    }
    *out = 0;
}

// Characters in the first byteCount bytes of text (-1: up to its terminator).
// FUNCTION: 0x0090EDA0
SPInt GUTF8Util::GetLength(const char *text, SPInt byteCount)
{
    const char *cursor = text;
    SPInt chars = 0;
    if (byteCount != -1)
    {
        while (cursor - text < byteCount && DecodeNextChar(&cursor))
            chars++;
    }
    else
    {
        while (DecodeNextChar(&cursor))
            chars++;
    }
    return chars;
}

// Byte offset of character charIndex, within byteCount bytes (-1: up to the
// terminator).
// FUNCTION: 0x0090EE10
SPInt GUTF8Util::GetByteIndex(SPInt charIndex, const char *text, SPInt byteCount)
{
    const char *cursor = text;
    if (byteCount != -1)
    {
        while (cursor - text < byteCount && charIndex > 0)
        {
            UInt32 ch = DecodeNextChar(&cursor);
            charIndex--;
            if (ch == 0)
                return cursor - text;
        }
        return cursor - text;
    }
    while (charIndex > 0)
    {
        UInt32 ch = DecodeNextChar(&cursor);
        charIndex--;
        if (ch == 0)
            return cursor - text;
    }
    return cursor - text;
}
