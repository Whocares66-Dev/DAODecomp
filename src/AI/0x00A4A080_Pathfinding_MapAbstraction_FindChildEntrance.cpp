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
    int EntranceCount(int block);
    int ParentEntrance(int block, int k);
    void FindChildEntrance(int superBlock, int superEntrance, int* outBlock, int* outEntrance);
};
}

// FUNCTION: 0x00A4A080
void Pathfinding::MapAbstraction::FindChildEntrance(int superBlock, int superEntrance, int* outBlock, int* outEntrance)
{
    int base = (blockColumns * (superBlock / ((blockColumns + 1) / 2)) + superBlock % ((blockColumns + 1) / 2)) * 2;
    int offsets[4] = { 0, blockColumns, 1, blockColumns + 1 };
    int count = 4;
    if (blockColumns % 2 == 1 && *outBlock % blockColumns == blockColumns - 1) {
        count = 2;
    }
    for (int i = 0; i < count; ++i) {
        for (int k = 0; k < EntranceCount(offsets[i] + base); ++k) {
            if (ParentEntrance(offsets[i] + base, k) == superEntrance) {
                *outBlock = offsets[i] + base;
                *outEntrance = k;
                return;
            }
        }
    }
    *outBlock = -1;
    *outEntrance = -1;
}
