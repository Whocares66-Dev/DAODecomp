// TinyXML 2.4.3 TiXmlBase::StringEqual (NXU copy): does p start with tag?
#include "NXU/TiXmlBase.h"

int __cdecl tolower(int c);

static inline int ToLower(int v, int encoding)
{
    if (encoding == 1)
    {
        if (v < 128)
            return tolower(v);
        return v;
    }
    else
    {
        return tolower(v);
    }
}

// FUNCTION: 0x008DE630
bool NXU::TiXmlBase::StringEqual(const char *p, const char *tag, bool ignoreCase, int encoding)
{
    if (!p || !*p)
    {
        return false;
    }

    const char *q = p;

    if (ignoreCase)
    {
        while (*q && *tag && ToLower(*q, encoding) == ToLower(*tag, encoding))
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    else
    {
        while (*q && *tag && *q == *tag)
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    return false;
}
