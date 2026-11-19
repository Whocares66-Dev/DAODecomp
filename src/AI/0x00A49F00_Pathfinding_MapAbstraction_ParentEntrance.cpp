void __cdecl _invalid_parameter_noinfo();

struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned char& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

namespace Pathfinding {
class MapAbstraction {
public:
    int blockSize;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int pad1[2];
    ByteVec memory;
    unsigned int BlockOffset(unsigned int index);
    int ParentEntrance(int block, int k);
};
}

// FUNCTION: 0x00A49F00
int Pathfinding::MapAbstraction::ParentEntrance(int block, int k)
{
    if (block != -1) {
        int* first = blocksFirst;
        int size;
        if (first == 0) {
            size = 0;
        } else {
            size = (int)(blocksLast - first);
        }
        if (size != blockRows * blockColumns) {
            unsigned int idx = BlockOffset(block) - k - 1;
            return memory[idx];
        }
    }
    return -1;
}
