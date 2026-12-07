#pragma once
// Compression: a free function (no this, no vftable, no RTTI), cdecl; signature
// from the matched definition (src/*/0x004E9AE0).
namespace Compression
{
bool ZlibUncompress(unsigned char *source, unsigned int sourceLength, unsigned char *dest,
                    unsigned int *destLength); // 0x004E9AE0
}
