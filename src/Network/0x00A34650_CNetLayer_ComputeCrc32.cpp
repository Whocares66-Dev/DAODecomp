// keeps its own CNetLayer: C2065 'crc32Table' : undeclared identifier
#include "CNetLayer.h"


// FUNCTION: 0x00A34650
unsigned int CNetLayer::ComputeCrc32(void* data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (!(length <= 0)) {
        const unsigned char* p = (const unsigned char*)data;
        do {
            unsigned int t = crc32Table[(p[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ t;
        } while (i < length);
    }
    return crc;
}
