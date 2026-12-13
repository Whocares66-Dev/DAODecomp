// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GUTF8Util: encoding and decoding of UTF-8 text.
#include "GUTF8Util.h"

// Bytes the UTF-8 form of a code point takes (0 for values UTF-8 cannot hold).
// FUNCTION: 0x0090E750
int GUTF8Util::GetEncodeCharSize(UInt32 codePoint)
{
    if (codePoint <= 0x7F)
        return 1;
    if (codePoint <= 0x7FF)
        return 2;
    if (codePoint <= 0xFFFF)
        return 3;
    if (codePoint <= 0x1FFFFF)
        return 4;
    if (codePoint <= 0x3FFFFFF)
        return 5;
    if (codePoint <= 0x7FFFFFFF)
        return 6;
    return 0;
}

static const UInt32 ReplacementChar = 0xFFFD;

// Stop before an invalid continuation byte or the string terminator.
#define READ_CONTINUATION(shift)                                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        byte = **cursor;                                                                                               \
        if (byte == 0)                                                                                                 \
            return 0;                                                                                                  \
        if ((byte & 0xC0) != 0x80)                                                                                     \
            return ReplacementChar;                                                                                    \
        (*cursor)++;                                                                                                   \
        codePoint |= (byte & 0x3F) << (shift);                                                                         \
    } while (0)

// Advance past the next character. Return zero at the terminator or U+FFFD
// for malformed input.
// FUNCTION: 0x0090E7B0
UInt32 GUTF8Util::DecodeNextChar(const char **cursor)
{
    char byte = **cursor;
    if (byte == 0)
        return 0;
    (*cursor)++;

    if ((byte & 0x80) == 0)
        return byte;

    if ((byte & 0xE0) == 0xC0)
    {
        UInt32 codePoint = (byte & 0x1F) << 6;
        READ_CONTINUATION(0);
        if (codePoint < 0x80)
            return ReplacementChar;
        return codePoint;
    }
    if ((byte & 0xF0) == 0xE0)
    {
        UInt32 codePoint = (byte & 0x0F) << 12;
        READ_CONTINUATION(6);
        READ_CONTINUATION(0);
        if (codePoint < 0x800)
            return ReplacementChar;
        if (codePoint >= 0xD800 && codePoint <= 0xDFFF)
            return ReplacementChar;
        if (codePoint == 0xFFFE || codePoint == 0xFFFF)
            return ReplacementChar;
        return codePoint;
    }
    if ((byte & 0xF8) == 0xF0)
    {
        UInt32 codePoint = (byte & 0x07) << 18;
        READ_CONTINUATION(12);
        READ_CONTINUATION(6);
        READ_CONTINUATION(0);
        if (codePoint < 0x10000)
            return ReplacementChar;
        return codePoint;
    }
    if ((byte & 0xFC) == 0xF8)
    {
        UInt32 codePoint = (byte & 0x03) << 24;
        READ_CONTINUATION(18);
        READ_CONTINUATION(12);
        READ_CONTINUATION(6);
        READ_CONTINUATION(0);
        if (codePoint < 0x200000)
            return ReplacementChar;
        return codePoint;
    }
    if ((byte & 0xFE) == 0xFC)
    {
        UInt32 codePoint = (byte & 0x01) << 30;
        READ_CONTINUATION(24);
        READ_CONTINUATION(18);
        READ_CONTINUATION(12);
        READ_CONTINUATION(6);
        READ_CONTINUATION(0);
        if (codePoint < 0x4000000)
            return ReplacementChar;
        return codePoint;
    }
    return ReplacementChar;
}

#undef READ_CONTINUATION

static inline char EncodeContinuation(UInt32 payload)
{
    return static_cast<char>(0x80 | (payload & 0x3F));
}

// Writes the UTF-8 form of a code point at out[*offset] and advances *offset.
// FUNCTION: 0x0090EA90
void GUTF8Util::EncodeChar(char *out, SPInt *offset, UInt32 codePoint)
{
    if (codePoint <= 0x7F)
    {
        out[(*offset)++] = static_cast<char>(codePoint);
    }
    else if (codePoint <= 0x7FF)
    {
        out[(*offset)++] = static_cast<char>(0xC0 | (codePoint >> 6));
        out[(*offset)++] = EncodeContinuation(codePoint);
    }
    else if (codePoint <= 0xFFFF)
    {
        out[(*offset)++] = static_cast<char>(0xE0 | (codePoint >> 12));
        out[(*offset)++] = EncodeContinuation(codePoint >> 6);
        out[(*offset)++] = EncodeContinuation(codePoint);
    }
    else if (codePoint <= 0x1FFFFF)
    {
        out[(*offset)++] = static_cast<char>(0xF0 | (codePoint >> 18));
        out[(*offset)++] = EncodeContinuation(codePoint >> 12);
        out[(*offset)++] = EncodeContinuation(codePoint >> 6);
        out[(*offset)++] = EncodeContinuation(codePoint);
    }
    else if (codePoint <= 0x3FFFFFF)
    {
        out[(*offset)++] = static_cast<char>(0xF8 | (codePoint >> 24));
        out[(*offset)++] = EncodeContinuation(codePoint >> 18);
        out[(*offset)++] = EncodeContinuation(codePoint >> 12);
        out[(*offset)++] = EncodeContinuation(codePoint >> 6);
        out[(*offset)++] = EncodeContinuation(codePoint);
    }
    else if (codePoint <= 0x7FFFFFFF)
    {
        out[(*offset)++] = static_cast<char>(0xFC | (codePoint >> 30));
        out[(*offset)++] = EncodeContinuation(codePoint >> 24);
        out[(*offset)++] = EncodeContinuation(codePoint >> 18);
        out[(*offset)++] = EncodeContinuation(codePoint >> 12);
        out[(*offset)++] = EncodeContinuation(codePoint >> 6);
        out[(*offset)++] = EncodeContinuation(codePoint);
    }
}

// Bytes the UTF-8 form of a wide string takes, up to charCount characters or
// its terminator.
// FUNCTION: 0x0090EBC0
SPInt GUTF8Util::GetEncodeStringSize(const wchar_t *wide, SPInt charCount)
{
    SPInt bytes = 0;
    if (charCount != -1)
    {
        for (int i = 0; i < charCount; i++)
        {
            if (wide[i] == 0)
                return bytes;
            bytes += GetEncodeCharSize(wide[i]);
        }
    }
    else
    {
        for (int i = 0;; i++)
        {
            if (wide[i] == 0)
                return bytes;
            bytes += GetEncodeCharSize(wide[i]);
        }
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
    {
        for (int i = 0; i < charCount; i++)
        {
            if (wide[i] == 0)
                break;
            EncodeChar(out, &offset, wide[i]);
        }
    }
    else
    {
        for (int i = 0; wide[i]; i++)
            EncodeChar(out, &offset, wide[i]);
    }
    out[offset] = 0;
}

// This decoder emits one wide character for each decoded code point.
static inline wchar_t ToWideChar(UInt32 codePoint)
{
    return static_cast<wchar_t>(codePoint >= 0xFFFF ? ReplacementChar : codePoint);
}

// The limit counts decoded characters, including any replaced with U+FFFD.
// FUNCTION: 0x0090ED00
void GUTF8Util::DecodeString(wchar_t *out, const char *text, SPInt charCount)
{
    if (charCount == -1)
    {
        while (UInt32 ch = DecodeNextChar(&text))
            *out++ = ToWideChar(ch);
    }
    else
    {
        while (charCount > 0)
        {
            UInt32 ch = DecodeNextChar(&text);
            charCount--;
            if (ch == 0)
                break;
            *out++ = ToWideChar(ch);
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
