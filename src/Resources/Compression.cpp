#include "PCH/CorePCH.h"
#include "Compression.h"

extern "C" int __cdecl uncompress(unsigned char *dest, unsigned long *destLength, const unsigned char *source,
                                  unsigned long sourceLength);

namespace Compression
{
// FUNCTION: 0x004E9AE0
bool __cdecl ZlibUncompress(unsigned char *source, unsigned int sourceLength, unsigned char *dest, unsigned int *destLength)
{
    unsigned long len = *destLength;
    int r = uncompress(dest, &len, source, sourceLength);
    *destLength = len;
    return r == 0;
}

} // namespace Compression
