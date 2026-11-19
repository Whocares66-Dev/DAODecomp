namespace ECFileAccess {
class PNGFileAccess {
public:
    unsigned int ComputeCrc(unsigned char* data, unsigned int length);
    char pad0[0x48];
    unsigned int crcTable[256];
};
}

// FUNCTION: 0x00A39600
unsigned int ECFileAccess::PNGFileAccess::ComputeCrc(unsigned char* data, unsigned int length) {
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    if (length > 0) {
        do {
            crc = (crc >> 8) ^ crcTable[(data[i] ^ crc) & 0xff];
            i = i + 1;
        } while (i < length);
    }
    return ~crc;
}
