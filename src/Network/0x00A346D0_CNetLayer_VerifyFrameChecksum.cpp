extern unsigned int DAT_00B58E10;
extern unsigned int DAT_00B58E14;

class CNetLayer {
public:
    unsigned int ComputeCrc32(void* data, unsigned int length);
    int VerifyFrameChecksum(void* packet, unsigned int length);
};

// FUNCTION: 0x00A346D0
int CNetLayer::VerifyFrameChecksum(void* packet, unsigned int length)
{
    if (length < DAT_00B58E10)
        return 0;
    unsigned int crc = ComputeCrc32((char*)packet + DAT_00B58E14, length - DAT_00B58E14);
    unsigned short stored = (unsigned short)(((unsigned char*)packet)[1] * 0x100 + ((unsigned char*)packet)[2]);
    if (stored == (unsigned short)crc && *(char*)packet == 'R')
        return 1;
    return 0;
}
