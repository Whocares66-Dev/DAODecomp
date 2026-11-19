namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int BlockOfCell(int column, int row);
    static int __stdcall EntranceCount(int block);
    int FloodFindRegion(int column, int row, int block);
    int RegionOfCell(int column, int row);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4BA20
int MapAbstraction::RegionOfCell(int column, int row)
{
    int block = BlockOfCell(column, row);
    int count = EntranceCount(block);
    if (count >= -1) {
        if (count > 0) {
            if (count == 1) {
                return 0;
            }
        } else {
            return -1;
        }
    }
    return FloodFindRegion(column, row, block);
}
