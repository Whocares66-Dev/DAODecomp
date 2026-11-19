namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    int FirstChildBlock(int superBlock);
    int Half() const { return (unk30 + 1) / 2; }
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4E550
int MapAbstractionBuilder::FirstChildBlock(int superBlock)
{
    int col = superBlock % Half();
    int row = superBlock / Half();
    return (row * unk30 + col) * 2;
}
