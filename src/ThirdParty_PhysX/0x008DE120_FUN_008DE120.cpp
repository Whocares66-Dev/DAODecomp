#include <string.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)


// operator+(const char*, const TiXmlString&)
// FUNCTION: 0x008DE120
NXU::TiXmlString operator+(const char* a, const NXU::TiXmlString& b)
{
    NXU::TiXmlString tmp;
    unsigned n = (unsigned)strlen(a);
    tmp.reserve(b.length() + n);
    tmp.append(a, n);
    tmp.append(b.data(), b.length());
    return tmp;
}
