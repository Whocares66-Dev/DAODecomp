#include "PCH/CorePCH.h"
#include "Compression.h"
#include <zlib.h>

namespace Compression
{
// FUNCTION: 0x004E9AE0
bool __cdecl ZlibUncompress(void *source, unsigned int sourceLength, void *dest, unsigned int *destLength)
{
    unsigned long len = *destLength;
    int r =
        uncompress(static_cast<unsigned char *>(dest), &len, static_cast<const unsigned char *>(source), sourceLength);
    *destLength = len;
    return r == 0;
}

} // namespace Compression
