#include "NXU/SchemaStream.h"
namespace NXU
{
} // namespace NXU
// Writes a boolean as an attribute or an indented element.
// FUNCTION: 0x008BA160
void NXU::SchemaBlock::FUN_008BA160(int value, const char *name, unsigned int attributeFlag)
{
    const char *text = "false";
    if (value)
        text = "true";
    if ((unsigned char)attributeFlag)
    {
        add(1, " %s=\"%s\"", name, text);
    }
    else
    {
        int limit = mDepth + 1;
        int count = 0;
        while (count < limit)
        {
            add(0, "  ");
            ++count;
        }
        add(0, "<%s>%s</%s>\r\n", name, text, name);
    }
}
