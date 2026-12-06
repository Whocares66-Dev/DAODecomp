// TOOLCHAIN: rtm
#include "DirtySDK/TagField.h"
#include <string.h>

namespace DirtySDK
{
extern const unsigned char g_tagFieldEncodeTable[256] = {
    7, 7, 7, 7, 7, 7, 7, 7,  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 14, 4, 7, 4, 4,
    7, 4, 4, 4, 4, 4, 4, 12, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0, 7, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,  2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,  2};
extern const unsigned char g_hexDigitChars[16] = {48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 97, 98, 99, 100, 101, 102};
extern const unsigned char g_tagFieldDecodeTable[256] = {
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   128, 128, 128, 128, 128, 128, 128, 10,
    11,  12,  13,  14,  15,  128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 10,  11,  12,  13,  14,  15,  128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
    128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128};
extern const unsigned char g_tagFieldCharClassTable[256] = {
    0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,
    22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,  41,  42,  43,
    44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,
    66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,  84,  85,  86,  87,
    88,  89,  90,  91,  92,  93,  94,  95,  96,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,
    78,  79,  80,  81,  82,  83,  84,  85,  86,  87,  88,  89,  90,  123, 124, 125, 126, 127, 128, 129, 130, 131,
    132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153,
    154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175,
    176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197,
    198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219,
    220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241,
    242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255};
// Real DirtySDK tagfield.c fivebit encode/decode tables (0x00AE5D50..0x00AE5E78; kept in non-COMDAT .rdata)
extern const char g_tagFieldFivebitEncode[33] = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ0123-";
extern const unsigned char g_tagFieldFivebitDecode[256] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 31,  255, 255, 27,  28,  29,  30,  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0,   1,
    2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,
    24,  25,  26,  255, 255, 255, 255, 255, 0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,
    14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,  26,  255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};

char g_tagFieldSeparator = '\n';

int g_tagFieldSeparatorEnabled = 1;

__forceinline int DecodedLength(unsigned char *value, unsigned char delim, int count)
{
    while (*value != delim)
    {
        unsigned char ch = *value;
        if (ch < 0x20)
            return count;
        if (ch == '%' && value[1] >= 0x20 && value[2] >= 0x20)
            value += 2;
        ++value;
        ++count;
    }
    return count;
}

__forceinline int DecodeBuffer(unsigned char *value, unsigned char *dest, int maxLen, unsigned char delim)
{
    int i = 1;
    if (1 < maxLen)
        do
        {
            unsigned char ch = *value;
            if (ch == delim || ch < 0x20)
                break;
            if (ch == '%' && value[1] == '%')
            {
                *dest = '%';
                value += 2;
                ++dest;
            }
            else if (ch == '%' && value[1] >= 0x20 && value[2] >= 0x20)
            {
                *dest = (g_tagFieldDecodeTable[value[1]] << 4) | g_tagFieldDecodeTable[value[2]];
                value += 3;
                ++dest;
            }
            else
            {
                *dest = ch;
                ++value;
                ++dest;
            }
            ++i;
        } while (i < maxLen);
    *dest = 0;
    return i - 1;
}

static __forceinline int FinishField(char *record, const char *name, char *out, int left)
{
    if (left < g_tagFieldSeparatorEnabled)
    {
        while (out != record)
        {
            --out;
            if (static_cast<unsigned char>(*out) < 32)
            {
                if (*out == '\n')
                    ++out;
                *out = 0;
                return -1;
            }
        }
        *out = 0;
        return -1;
    }
    if (g_tagFieldSeparatorEnabled && name)
        *out++ = g_tagFieldSeparator;
    *out = 0;
    return out - record;
}

// FUNCTION: 0x00443FC0
unsigned char *TagFieldReserve(unsigned char *record, int size, const unsigned char *volatile nameArg, int length)
{
    struct
    {
        int nameLength;
        int hasName;
    } field;
    field.hasName = 1;
    unsigned char *p = record;
    const unsigned char *name = nameArg;
    if (!record)
        return 0;
    if (*record == '=')
        return 0;
    if (!name)
    {
        *record = 0;
        name = (unsigned char *)"";
        field.hasName = 0;
    }

    for (field.nameLength = 0; name[field.nameLength]; ++field.nameLength)
    {
        if (*p)
            ++p;
    }

    for (; *p; ++p)
    {
        if (*p != '=')
            continue;
        if (p[-1] <= ' ')
            return 0;
        unsigned char *start = p - field.nameLength;
        if (start != record && start[-1] > ' ')
            continue;
        const unsigned char *q = name;
        while (g_tagFieldCharClassTable[*start] == g_tagFieldCharClassTable[*q])
        {
            ++start;
            ++q;
        }
        if (!*q)
            break;
    }

    if (*p)
    {
        unsigned char *scan = p;
        unsigned char *space = 0;
        while (*scan >= ' ')
        {
            if (*scan == ' ')
                space = scan;
            else if (*scan == '=' && space)
            {
                scan = space;
                break;
            }
            ++scan;
        }
        if (*scan < ' ')
        {
            do
            {
                if (!*scan)
                    break;
                ++scan;
            } while (*scan < ' ');
        }
        p -= field.nameLength;
        while ((*p = *scan) != 0)
        {
            ++p;
            ++scan;
        }
    }

    int sep;
    if (p == record || p[-1] < ' ' || p[-1] == g_tagFieldSeparator)
        sep = 0;
    else
        sep = 1;
    if (size - (p - record) < g_tagFieldSeparatorEnabled + sep + field.nameLength + 2 + length)
        return 0;
    if (sep)
        *p++ = g_tagFieldSeparator;
    while (*name)
        *p++ = *name++;
    if (field.hasName)
        *p++ = '=';
    *p = 0;
    return p;
}

// FUNCTION: 0x004441A0
const char *TagFieldFind(const char *recordArg, const char *nameArg)
{
    const unsigned char *record = reinterpret_cast<const unsigned char *>(recordArg);
    const unsigned char *name = reinterpret_cast<const unsigned char *>(nameArg);
    unsigned char diff = 0;
    if (!record || !name || !*name)
        return 0;
    const unsigned char *p = name;
    do
    {
        if (!*record)
            return 0;
        diff |= g_tagFieldCharClassTable[*p++] ^ g_tagFieldCharClassTable[*record++];
    } while (*p);
    int len = p - name;
    if (!diff && *record == '=')
        return reinterpret_cast<const char *>(record + 1);
    if (*record)
    {
        ++record;
        while (*record)
        {
            if (*record == '=')
            {
                if (record[-1] <= ' ')
                    return 0;
                const unsigned char *start = record - len;
                const unsigned char *q = start;
                if (start[-1] <= ' ')
                {
                    if (g_tagFieldCharClassTable[*q] == g_tagFieldCharClassTable[name[q - start]])
                    {
                        do
                        {
                            ++q;
                        } while (g_tagFieldCharClassTable[*q] == g_tagFieldCharClassTable[name[q - start]]);
                    }
                    if (q == record)
                        return reinterpret_cast<const char *>(record + 1);
                }
            }
            ++record;
        }
    }
    return 0;
}

// FUNCTION: 0x004442A0
int TagFieldGetDelim(unsigned char *value, unsigned char *destination, int maxLen, unsigned char *defaultValue)
{
    if (!value)
    {
        if (!defaultValue)
            return -1;
        int i = 1;
        if (1 < maxLen)
            do
            {
                if (!*defaultValue)
                    break;
                *destination++ = *defaultValue++;
                ++i;
            } while (i < maxLen);
        *destination = 0;
        return i - 1;
    }
    int i = 1;
    unsigned char delim = 0x21;
    if (1 < maxLen)
        do
        {
            unsigned char ch = *value;
            if (ch < delim)
                break;
            bool quoted = ch == 0x22;
            delim ^= quoted;
            *destination++ = ch;
            ++i;
            ++value;
        } while (i < maxLen);
    *destination = 0;
    return i - 1;
}

// FUNCTION: 0x00444330
int TagFieldSetNumber(char *record, int size, const char *name, int number)
{
    unsigned value = number;
    if (number < 10)
    {
        if (number < 0)
        {
            value = 0u - value;
        }
        else
        {
            char *out = (char *)TagFieldReserve((unsigned char *)record, size, (const unsigned char *)name, 1);
            if (!out)
                return -1;
            *out++ = (char)number + '0';
            if (g_tagFieldSeparatorEnabled && name)
                *out++ = g_tagFieldSeparator;
            *out = 0;
            return out - record;
        }
    }

    // Twelve bytes hold ten decimal digits, a minus sign, and the terminator.
    int buffer[3];
    char *end = reinterpret_cast<char *>(&buffer) + sizeof(buffer) - 1;
    char *p = end;
    *p = 0;
    do
    {
        *--p = (char)(value % 10) + '0';
        value /= 10;
    } while (value);
    if (number < 0)
        *--p = '-';

    char *out = (char *)TagFieldReserve((unsigned char *)record, size, (const unsigned char *)name, end - p);
    if (!out)
        return -1;
    while (*p)
        *out++ = *p++;
    if (g_tagFieldSeparatorEnabled && name)
        *out++ = g_tagFieldSeparator;
    *out = 0;
    return out - record;
}

// FUNCTION: 0x00444430
int TagFieldGetNumber(const char *value, int fallback)
{
    int sign = 1;
    unsigned int base = 10;
    if (!value)
        return fallback;
    if (*value == '-')
    {
        value++;
        sign = -1;
    }
    else if (*value == '$')
    {
        base = 16;
        value++;
    }
    else if (*value == '+')
    {
        value++;
    }
    int number = 0;
    unsigned int digit = g_tagFieldDecodeTable[*value];
    while (digit < base)
    {
        number = number * base + digit;
        digit = g_tagFieldDecodeTable[*++value];
    }
    return number * sign;
}

// FUNCTION: 0x004444A0
unsigned int TagFieldGetAddress(unsigned char *text, unsigned int fallback)
{
    unsigned int value = 0;
    if (text == 0)
        return fallback;
    for (;;)
    {
        char ch = (char)*text;
        if (ch < '0' || (signed char)*text > '9')
        {
            if (ch != '.')
                break;
            value = value << 8;
        }
        else
        {
            value = (value & 0xffffff00) | ((ch & 0xf) + (value & 0xff) * 10);
        }
        text++;
    }
    return value;
}

// FUNCTION: 0x004444F0
int TagFieldGetString(const char *value, char *dest, int maxLen, const char *def)
{
    if (!value)
    {
        if (!def)
            return -1;
        if (!dest)
            return strlen(def);
        int i = 1;
        if (1 < maxLen)
            do
            {
                if (!*def)
                    break;
                *dest++ = *def++;
                ++i;
            } while (i < maxLen);
        *dest = 0;
        return i - 1;
    }
    unsigned char delim;
    if (*value == '"')
    {
        delim = '"';
        ++value;
    }
    else
    {
        delim = ' ';
    }
    if (!dest)
        return DecodedLength((unsigned char *)value, delim, 0);
    if (maxLen < 1)
        return -1;
    return DecodeBuffer((unsigned char *)value, (unsigned char *)dest, maxLen, delim);
}

// FUNCTION: 0x00444640
int TagFieldSetBinary(char *tag, int ignored, const char *separator, const unsigned char *bytes, int count)
{
    unsigned int savedBytes = (unsigned int)bytes;
    if (count < 0)
        return -1;
    unsigned char *out =
        TagFieldReserve((unsigned char *)tag, ignored, (const unsigned char *)separator, count * 2 + 1);
    if (out == 0)
        return -1;
    *out++ = '$';
    while (count > 0)
    {
        *out++ = g_hexDigitChars[*(unsigned char *)savedBytes >> 4];
        *out++ = g_hexDigitChars[*(unsigned char *)savedBytes & 0xf];
        ++savedBytes;
        --count;
    }
    if (g_tagFieldSeparatorEnabled && separator)
        *out++ = g_tagFieldSeparator;
    *out = 0;
    return (int)out - (int)tag;
}

// FUNCTION: 0x004446E0
unsigned char *TagFieldSplit(unsigned char *input, unsigned char *output, int size)
{
    unsigned char *p = input;
    if (!p || !*p)
        return 0;
    if (*p == '"')
    {
        ++p;
        while (*p && *p != '"')
            ++p;
    }
    while (*p && *p != '=')
        ++p;
    if (!*p)
        return 0;
    unsigned char *end = p;
    while (p != input && *p > ' ')
        --p;
    if (*p <= ' ')
        ++p;
    if (size > 0 && output)
    {
        while (p < end && size > 1)
        {
            *output++ = *p++;
            --size;
        }
        *output = 0;
    }
    return end + 1;
}

// Removes a tag and its value from the record, trimming the whitespace left.
// FUNCTION: 0x00444780
int TagFieldDelete(char *recordArg, const char *name)
{
    unsigned char *record = reinterpret_cast<unsigned char *>(recordArg);
    unsigned char *data = reinterpret_cast<unsigned char *>(const_cast<char *>(TagFieldFind(recordArg, name)));
    if (!data)
        return -1;
    unsigned char *out = data;
    while (out != record && out[-1] > ' ')
        --out;

    unsigned char *scan = data;
    unsigned char *end = data;
    while (*scan >= ' ')
    {
        if (*scan == '=')
            break;
        if (*scan == ' ')
            end = scan;
        ++scan;
    }
    if (*scan != '=')
        end = scan;
    while (*end > 0 && *end <= ' ')
        ++end;
    while (*end)
        *out++ = *end++;
    while (out != record && out[-1] <= ' ')
        --out;
    *out = 0;
    return 0;
}

// FUNCTION: 0x00444830
int TagFieldSetString(char *record, int size, const char *name, const char *text)
{
    const unsigned char *value = reinterpret_cast<const unsigned char *>(text);
    if (!value)
    {
        TagFieldDelete(record, name);
        return 0;
    }
    char *out = (char *)TagFieldReserve((unsigned char *)record, size, (const unsigned char *)name, 2);
    if (!out)
        return -1;
    int left = record + size - out - 1;
    const unsigned char *scan = value;
    while (*scan)
    {
        if (*scan == ' ' || *scan == ',')
        {
            *out++ = '"';
            left -= 2;
            break;
        }
        ++scan;
    }
    while (*value && left > 0)
    {
        if (g_tagFieldEncodeTable[*value] & 1)
        {
            if (left >= 3)
            {
                *out++ = '%';
                *out++ = g_hexDigitChars[*value >> 4];
                *out++ = g_hexDigitChars[*value & 15];
            }
            left -= 3;
        }
        else
        {
            *out++ = *value;
            --left;
        }
        ++value;
    }
    if (*scan == ' ' || *scan == ',')
        *out++ = '"';
    return FinishField(record, name, out, left);
}
} // namespace DirtySDK
