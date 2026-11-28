#include <string.h>
#include <stddef.h>
#include "../../third_party/src/tinyxml-2.4.3/tinyxml/tinystr.h"
class TiXmlBase
{
  public:
    struct Entity
    {
        const char *str;
        unsigned strLength;
        char chr;
    };
    static Entity entity[5];
    static void ConvertUTF32ToUTF8(unsigned long, char *, int *) throw();
};
__forceinline bool noEntity()
{
    return false;
}
// Decodes a numeric or named XML entity.
// FUNCTION: 0x008DE820
const char *FUN_008DE820(const char *p, char *value, int *length, int encoding)
{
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
        if (encoding == 1)
            TiXmlBase::ConvertUTF32ToUTF8(ucs, value, length);
        else
        {
            *value = (char)ucs;
            *length = 1;
        }
        return p + delta + 1;
    }
    for (i = 0; i < 5; ++i)
    {
        if (strncmp(TiXmlBase::entity[i].str, p, TiXmlBase::entity[i].strLength) == 0)
        {
            *value = TiXmlBase::entity[i].chr;
            *length = 1;
            return p + TiXmlBase::entity[i].strLength;
        }
    }
    *value = *p;
    return p + 1;
}
