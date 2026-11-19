namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    unsigned char EncodeEdgeByte(int blockA, int blockB, unsigned int lowBits);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4E4B0
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int blockA, int blockB, unsigned int lowBits)
{
    int half = (unk30 + 1) / 2;
    int d = blockA - blockB;
    if (d == 1)
        return (unsigned char)(lowBits | 0x60);
    if (d == -1)
        return (unsigned char)(lowBits | 0x20);
    if (d == half)
        return (unsigned char)lowBits;
    if (d == -half)
        return (unsigned char)(lowBits | 0x40);
    if (d == half + 1)
        return (unsigned char)(lowBits | 0xe0);
    if (d == half - 1)
        return (unsigned char)(lowBits | 0x80);
    if (d == 1 - half)
        return (unsigned char)(lowBits | 0xc0);
    if (d == -1 - half)
        return (unsigned char)(lowBits | 0xa0);
    return 0;
}
