#include <string.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU { TiXmlString operator+(const TiXmlString&, const char*); }
// Constructs a string by appending a C string to an existing string.
// FUNCTION: 0x008DE080
NXU::TiXmlString NXU::operator+(const NXU::TiXmlString& a, const char* b)
{
    NXU::TiXmlString result;
    unsigned len = strlen(b);
    result.reserve(a.length() + len);
    result.append(a.data(), a.length());
    result.append(b, len);
    return result;
}


