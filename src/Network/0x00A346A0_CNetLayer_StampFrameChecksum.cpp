// Candidate for 0x00A346A0 CNetLayer::StampFrameChecksum.

extern unsigned int DAT_00B58E10;
extern unsigned int DAT_00B58E14;

class CNetLayer {
public:
    void StampFrameChecksum(void* packet, unsigned int length);
    unsigned int ComputeCrc32(void* data, unsigned int length);
};

// FUNCTION: 0x00A346A0
void CNetLayer::StampFrameChecksum(void* packet, unsigned int length)
{
    if (length >= DAT_00B58E10) {
        unsigned int skip = DAT_00B58E14;
        unsigned int crc = ComputeCrc32((char*)packet + skip, length - skip);
        unsigned short v = (unsigned short)crc;
        ((unsigned char*)packet)[1] = (unsigned char)(v >> 8);
        ((unsigned char*)packet)[2] = (unsigned char)v;
    }
}
