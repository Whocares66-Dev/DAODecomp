// Candidate for 0x004CA960 Crc32.
#include <windows.h>

extern unsigned int g_crc32Table[256];

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char* data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0) {
        do {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}
