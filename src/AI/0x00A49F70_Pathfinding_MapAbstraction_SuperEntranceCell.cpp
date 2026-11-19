void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
class ByteVec {
public:
    unsigned char* first;
    unsigned char* last;
    unsigned char* end;
    unsigned int size() const {
        return (first == 0) ? 0 : (unsigned int)(last - first);
    }
    unsigned char& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};

class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int unk1C;
    int unk20;
    ByteVec memory;
    unsigned int BlockOffset(unsigned int index);
    int SuperBlockCells();
    void SuperEntranceCell(int block, int entrance, int* outColumn, int* outRow);
};
}

__declspec(noinline) int Pathfinding::MapAbstraction::SuperBlockCells()
{
    return blockColumns;
}

// FUNCTION: 0x00A49F70
void Pathfinding::MapAbstraction::SuperEntranceCell(int block, int entrance, int* outColumn, int* outRow)
{
    int index = blockRows * blockColumns + block;
    int count = (blocksFirst == 0) ? 0 : (((int)blocksLast - (int)blocksFirst) >> 2);
    if (index >= count) {
        *outRow = 0;
        *outColumn = 0;
        return;
    }
    int half = (blockColumns + 1) / 2;
    int twice = entrance * 2;
    unsigned int idx1 = BlockOffset(index) + twice;
    *outColumn = (int)memory[idx1] >> 4;
    unsigned int idx2 = BlockOffset(index) + twice;
    *outRow = memory[idx2] & 0xf;
    int rem = block % half;
    int quot = block / half;
    int c1 = SuperBlockCells();
    int v = (c1 * *outColumn) / 16;
    int c2 = SuperBlockCells();
    *outColumn = v + c2 * rem;
    int c3 = SuperBlockCells();
    int w = (c3 * *outRow) / 16;
    int c4 = SuperBlockCells();
    *outRow = w + c4 * quot;
}
