class CNetLayer {
public:
    void BuildCrc32Table();
private:
    int pad0[0x42954 / 4];
    unsigned int crc32Table[256];
};

// FUNCTION: 0x00A34610
void CNetLayer::BuildCrc32Table()
{
    for (unsigned int i = 0; i <= 0xff; ++i) {
        unsigned int c = i;
        for (int k = 8; k != 0; --k) {
            if (c & 1)
                c = (c >> 1) ^ 0xedb88320;
            else
                c = c >> 1;
        }
        crc32Table[i] = c;
    }
}
