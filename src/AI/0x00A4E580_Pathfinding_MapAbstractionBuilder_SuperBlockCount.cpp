// Candidate for 0x00A4E580 Pathfinding::MapAbstractionBuilder::SuperBlockCount.

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int blocksX;
    int blocksY;
    int SuperBlockCount();
};
}

// FUNCTION: 0x00A4E580
int Pathfinding::MapAbstractionBuilder::SuperBlockCount()
{
    return ((blocksY - 1) / 2) * ((blocksX + 1) / 2) + 1 + (blocksX - 1) / 2;
}
