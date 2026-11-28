#include "TiXmlBase.h"
#include <ctype.h>
// FUNCTION: 0x008DE4E0
const char *TiXmlBase::SkipWhiteSpace(const char *p, int encoding)
{
    if (!p || !*p)
        return 0;
    if (encoding == 1)
    {
        while (*p)
        {
            const unsigned char c = (unsigned char)*p;
            if (c == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf)
                p += 3;
            else if (c == 0xef && (unsigned char)p[1] == 0xbf && (unsigned char)p[2] == 0xbe)
                p += 3;
            else if (c == 0xef && (unsigned char)p[1] == 0xbf && (unsigned char)p[2] == 0xbf)
                p += 3;
            else if (isspace(c) || c == '\n' || c == '\r' || *p == '\n' || *p == '\r')
                ++p;
            else
                break;
        }
    }
    else
    {
        unsigned char c;
        while (((c = (unsigned char)*p) && (isspace(c) || c == '\n' || c == '\r')) || *p == '\n' || *p == '\r')
            ++p;
    }
    return p;
}
