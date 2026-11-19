extern unsigned int g_crc32Table[256];

// FUNCTION: 0x004CA9A0
unsigned int Crc32Wide(void* data, int length)
{
    unsigned int crc = 0xFFFFFFFFu;
    unsigned int n = (unsigned int)(length * 2);
    if (n != 0) {
        unsigned char* p = (unsigned char*)data + 1;
        unsigned int count = ((n - 1) >> 1) + 1;
        do {
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[-1]];
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[0]];
            p += 2;
            --count;
        } while (count != 0);
    }
    return ~crc;
}
