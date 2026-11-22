struct SuperPair {
    short hi;
    short lo;
};
namespace std {
template<class T> class vector {
public:
    void resize(unsigned int count, T value);
    void push_back(const T& value);
};
}

namespace Pathfinding {
struct Block {
    unsigned short offset;
    unsigned char entranceCount;
    unsigned char unk3;
};

class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    Block* blocksFirst;
    Block* blocksLast;
    Block* blocksEnd;
    int unk20;
    unsigned char* memFirst;
    unsigned char* memLast;
    unsigned char* memEnd;
    unsigned int BlockOffset(unsigned int index);
    int EdgesEnd(int block, int offset);
    int EdgesBegin(unsigned int index, unsigned int count);
    void SuperNeighbours(int block, int entrance, std::vector<SuperPair>* out);
};
}

void __cdecl _invalid_parameter_noinfo();
__forceinline unsigned int checkedBytes(unsigned char* first, unsigned char* last)
{
    return first == 0 ? 0 : (unsigned int)(last - first);
}
__forceinline int checkedCount(Pathfinding::Block* first, Pathfinding::Block* last)
{
    return first == 0 ? 0 : int(last - first);
}

__forceinline short addBlock(int block, int delta)
{
    return (short)(block + delta);
}

// FUNCTION: 0x00A4AD70
void Pathfinding::MapAbstraction::SuperNeighbours(int block, int entrance, std::vector<SuperPair>* out)
{
    int index = blockColumns * blockRows + block;
    out->resize(0, SuperPair());
    if (index >= blockColumns * blockRows) {
        Block* first = blocksFirst;
        int count;
        if (first == 0) {
            count = 0;
        } else {
            count = (int)(blocksLast - first);
        }
        if ((int)index < count) {
            if (!((unsigned int)index < (unsigned int)checkedCount(first, blocksLast))) {
                _invalid_parameter_noinfo();
            }
            if (entrance < (int)blocksFirst[index].entranceCount) {
                int end = EdgesEnd(index, entrance);
                unsigned int begin = (unsigned int)EdgesBegin(index, entrance);
                int superColumns = (blockColumns + 1) / 2;
                for (; begin < (unsigned int)end; ++begin) {
                    if (!((unsigned int)index < (unsigned int)checkedCount(blocksFirst, blocksLast))) {
                        _invalid_parameter_noinfo();
                    }
                    Block* blockData = blocksFirst + index;
                    unsigned int off = BlockOffset(index) + begin
                        + (unsigned int)blockData->entranceCount * 2;
                    if (!(off < checkedBytes(memFirst, memLast))) {
                        _invalid_parameter_noinfo();
                    }
                    unsigned char edge = memFirst[off];
                    SuperPair entry;
                    short neighbourEntrance = (short)(char)(edge & 0x1f);

                    entry.lo = neighbourEntrance;
                    switch (edge >> 5) {
                    case 0:
                        entry.hi = (short)(block - superColumns);
                        out->push_back(entry);
                        break;
                    case 1:
                        entry.hi = (short)(block + 1);
                        out->push_back(entry);
                        break;
                    case 2:
                        entry.hi = (short)(block + superColumns);
                        out->push_back(entry);
                        break;
                    case 3:
                        entry.hi = addBlock(block, -1);
                        out->push_back(entry);
                        break;
                    case 7:
                        entry.hi = (short)(block - (superColumns + 1));
                        out->push_back(entry);
                        break;
                    case 4:
                        entry.hi = addBlock(block, 1 - superColumns);
                        out->push_back(entry);
                        break;
                    case 5:
                        entry.hi = (short)(block + superColumns + 1);
                        out->push_back(entry);
                        break;
                    case 6:
                        entry.hi = (short)(block + superColumns - 1);
                        out->push_back(entry);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}
