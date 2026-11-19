namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    unsigned char EncodeEdgeByte(int* record);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4E420
unsigned char MapAbstractionBuilder::EncodeEdgeByte(int* record)
{
    int d = record[0] - record[2];
    if (d == 1)
        return (unsigned char)(record[3] | 0x60);
    if (d == -1)
        return (unsigned char)(record[3] | 0x20);
    if (d == unk30)
        return (unsigned char)record[3];
    if (d == -unk30)
        return (unsigned char)(record[3] | 0x40);
    if (d == unk30 + 1)
        return (unsigned char)(record[3] | 0xe0);
    if (d == unk30 - 1)
        return (unsigned char)(record[3] | 0x80);
    if (d == 1 - unk30)
        return (unsigned char)(record[3] | 0xc0);
    if (d == -1 - unk30)
        return (unsigned char)(record[3] | 0xa0);
    return 0;
}
