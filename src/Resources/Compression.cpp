#include "PCH/ResourcesPCH.h"
#include "Compression.h"

extern "C" int __cdecl uncompress(unsigned char *dest, unsigned long *destLength, const unsigned char *source,
                                  unsigned long sourceLength);

namespace Compression
{
// FUNCTION: 0x004E9AE0
bool __cdecl ZlibUncompress(void *source, unsigned int sourceLength, void *dest, unsigned int *destLength)
{
    unsigned long len = *destLength;
    int r = uncompress((unsigned char *)dest, &len, (const unsigned char *)source, sourceLength);
    *destLength = len;
    return r == 0;
}

} // namespace Compression
