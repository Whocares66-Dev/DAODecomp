#include "TiXmlBase.h"
// FUNCTION: 0x008DE1C0
void TiXmlBase::ConvertUTF32ToUTF8(unsigned long input, char *output, int *length)
{
    unsigned int firstByteMark[7] = {0, 0, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc};
    if (input < 0x80)
        *length = 1;
    else if (input < 0x800)
        *length = 2;
    else if (input < 0x10000)
        *length = 3;
    else if (input < 0x200000)
        *length = 4;
    else
    {
        *length = 0;
        return;
    }
    output += *length;
    switch (*length)
    {
    case 4:
        --output;
        *output = (input & 0x3f) | 0x80;
        input >>= 6;
    case 3:
        --output;
        *output = (input & 0x3f) | 0x80;
        input >>= 6;
    case 2:
        --output;
        *output = (input & 0x3f) | 0x80;
        input >>= 6;
    case 1:
        --output;
        *output = input | firstByteMark[*length];
    }
}
