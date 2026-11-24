// Candidate for 0x005CC6F0 String::LowerCaseCrc32.
#include "ECBase/ECString.h"

static __forceinline unsigned int CrcOf(const ECBase::ECString& s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

// FUNCTION: 0x005CC6F0
unsigned int ECBase::ECString::LowerCaseCrc32()
{
    return CrcOf(ToLowerAscii());
}
