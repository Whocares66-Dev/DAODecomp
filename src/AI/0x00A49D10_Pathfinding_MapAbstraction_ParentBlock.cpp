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
    int ParentBlock(int block);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A49D10
int MapAbstraction::ParentBlock(int block)
{
    int* first = blocksFirst;
    int size;
    if (first == 0) {
        size = 0;
    } else {
        size = (int)(blocksLast - first);
    }
    if (size == blockRows * blockColumns) {
        return -1;
    }
    int col = block % blockColumns;
    int row = block / blockColumns;
    return col / 2 + ((blockColumns + 1) / 2) * (row / 2);
}
