namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    int ParentBlock(int block);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4E5B0
int MapAbstractionBuilder::ParentBlock(int block)
{
    int col = block % unk30;
    int row = block / unk30;
    return col / 2 + ((unk30 + 1) / 2) * (row / 2);
}
