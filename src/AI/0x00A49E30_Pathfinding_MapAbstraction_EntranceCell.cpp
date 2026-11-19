void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    unsigned char* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned char& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};

class MapAbstraction {
public:
    int blockSize;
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
    void EntranceCell(int block, int entrance, int* outColumn, int* outRow);
};
}

// FUNCTION: 0x00A49E30
void Pathfinding::MapAbstraction::EntranceCell(int block, int entrance, int* outColumn, int* outRow)
{
    if (block >= 0 && block < blockRows * blockColumns) {
        unsigned int count = blocksFirst == 0 ? 0 : (unsigned int)(blocksLast - blocksFirst);
        if (!((unsigned int)block < count)) {
            _invalid_parameter_noinfo();
        }
        if (entrance < (int)*((unsigned char*)blocksFirst + block * 4 + 2)) {
            int off = (int)BlockOffset((unsigned int)block) + entrance * 2;
            int v = memory[(unsigned int)off];
            *outColumn = (block % blockColumns) * blockSize + v % blockSize;
            *outRow = (block / blockColumns) * blockSize + v / blockSize;
            return;
        }
    }
    *outColumn = -1;
    *outRow = -1;
}
