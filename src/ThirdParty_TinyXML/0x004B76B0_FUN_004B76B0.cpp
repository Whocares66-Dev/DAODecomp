#include <string.h>
#include <stddef.h>
#include "../../third_party/src/tinyxml-2.5.3/tinyxml/tinystr.h"
enum TiXmlEncoding
{
    TIXML_ENCODING_UNKNOWN,
    TIXML_ENCODING_UTF8,
    TIXML_ENCODING_LEGACY
};
class TiXmlBase
{
  public:
    struct Entity
    {
        const char *str;
        unsigned int strLength;
        char chr;
    };
    static Entity entity[5];
    static void ConvertUTF32ToUTF8(unsigned long, char *, int *);
    static const char *GetEntity(const char *, char *, int *, TiXmlEncoding);
};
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

// Decodes an XML character entity.
// FUNCTION: 0x004B76B0
const char *TiXmlBase::GetEntity(const char *p, char *value, int *length, TiXmlEncoding encoding)
{
    // Presume an entity, and pull it out.
    TiXmlString ent;
    int i;
    *length = 0;

    if (*(p + 1) && *(p + 1) == '#' && *(p + 2))
    {
        unsigned long ucs = 0;
        ptrdiff_t delta = 0;
        unsigned mult = 1;

        if (*(p + 2) == 'x')
        {
            // Hexadecimal.
            if (!*(p + 3))
                return 0;

            const char *q = p + 3;
            q = strchr(q, ';');

            if (!q || !*q)
                return 0;

            delta = q - p;
            --q;

            while (*q != 'x')
            {
                if (*q >= '0' && *q <= '9')
                    ucs += mult * (*q - '0');
                else if (*q >= 'a' && *q <= 'f')
                    ucs += mult * (*q - 'a' + 10);
                else if (*q >= 'A' && *q <= 'F')
                    ucs += mult * (*q - 'A' + 10);
                else
                    return 0;
                mult *= 16;
                --q;
            }
        }
        else
        {
            // Decimal.
            if (!*(p + 2))
                return 0;

            const char *q = p + 2;
            q = strchr(q, ';');

            if (!q || !*q)
                return 0;

            delta = q - p;
            --q;

            while (*q != '#')
            {
                if (*q >= '0' && *q <= '9')
                    ucs += mult * (*q - '0');
                else
                    return 0;
                mult *= 10;
                --q;
            }
        }
        if (encoding == TIXML_ENCODING_UTF8)
        {
            // convert the UCS to UTF-8
            ConvertUTF32ToUTF8(ucs, value, length);
        }
        else
        {
            *value = (char)ucs;
            *length = 1;
        }
        return p + delta + 1;
    }

    // Now try to match it.
    for (i = 0; i < 5; ++i)
    {
        if (strncmp(entity[i].str, p, entity[i].strLength) == 0)
        {

            *value = entity[i].chr;
            *length = 1;
            return (p + entity[i].strLength);
        }
    }

    // So it wasn't an entity, its unrecognized, or something like that.
    *value = *p; // Don't put back the last one, since we return it!
    //*length = 1;	// Leave unrecognized entities - this doesn't really
    // work.
    // Just writes strange XML.
    return p + 1;
}
