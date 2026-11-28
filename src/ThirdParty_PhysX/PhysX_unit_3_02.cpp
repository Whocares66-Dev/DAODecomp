#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "NXU/SchemaStream.h"
#include <string.h>

namespace NXU
{
static bool isSep(unsigned char ch)
{
    bool separator = false;
    if (ch < 32 || ch >= 126 || ch == '%' || ch == '"' || ch == 39)
        separator = true;
    return separator;
}

static bool isSep(const char *text)
{
    bool separator = false;
    while (*text)
    {
        if (isSep(static_cast<unsigned char>(*text++)))
        {
            separator = true;
            break;
        }
    }
    return separator;
}

static char hex(char nibble)
{
    if (nibble < 10)
        nibble += '0';
    else
        nibble += 'A' - 10;
    return nibble;
}

extern char DAT_00C3CBE0[];

static const char *filterOutputString(const char *value)
{
    const char *result = value;
    if (isSep(value) && static_cast<int>(strlen(value)) < 1024)
    {
        char *out = DAT_00C3CBE0;
        while (*value)
        {
            char ch = *value++;
            if (isSep(static_cast<unsigned char>(ch)))
            {
                *out++ = '%';
                *out++ = hex(ch >> 4);
                *out++ = hex(ch & 15);
            }
            else
            {
                *out++ = ch;
            }
        }
        *out = 0;
        result = DAT_00C3CBE0;
    }
    return result;
}
} // namespace NXU

// Writes a filtered string as an XML attribute or an indented element.
// FUNCTION: 0x008BA350
void NXU::SchemaBlock::FUN_008BA350(const char *value, const char *name, bool attribute)
{
    const char *text = filterOutputString(value ? value : "");
    if (attribute)
    {
        add(true, " %s=\"%s\"", name, text);
    }
    else
    {
        int depth = mDepth + 1;
        for (int i = 0; i < depth; ++i)
            add(false, "  ");
        add(false, "<%s>%s</%s>\r\n", name, text, name);
    }
}
