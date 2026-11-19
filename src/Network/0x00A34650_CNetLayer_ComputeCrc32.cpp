// keeps its own CNetLayer: C2065 'crcTable' : undeclared identifier
class CNetLayer {
public:
    unsigned int ComputeCrc32(void* data, unsigned int length);
private:
    int pad0[(0x42954 - 0) / 4];
    unsigned int crcTable[256];
};

// FUNCTION: 0x00A34650
unsigned int CNetLayer::ComputeCrc32(void* data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (!(length <= 0)) {
        const unsigned char* p = (const unsigned char*)data;
        do {
            unsigned int t = crcTable[(p[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ t;
        } while (i < length);
    }
    return crc;
}
