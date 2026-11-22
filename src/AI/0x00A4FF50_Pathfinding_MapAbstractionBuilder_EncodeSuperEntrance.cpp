#include "Pathfinding/MapAbstraction.h"

namespace ECMemory { void __cdecl Free(void*) throw(); }
namespace std {
template<> __forceinline void vector<unsigned int>::_Tidy() throw() {
    if (first) ECMemory::Free(first);
    first = 0;
    last = 0;
    end = 0;
}
}

struct Entry {
    unsigned short offset;
    unsigned char count, unk3;
};

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int blocksX, blocksY, blockSide, blockArea, unk40;

    int FirstChildBlock(int superBlock);
    __declspec(noinline) int ParentBlock(int block) {
        int col = block % blocksX;
        int row = block / blocksX;
        return col / 2 + ((blocksX + 1) / 2) * (row / 2);
    }
    int ParentEntrance(void* offsets, void* bytes, unsigned block, int entrance);
    int AddEdgeByte(void* bytes, int start, int count, int fromBlock, int fromEntrance, int toBlock, int toEntrance);
    void WriteByte(unsigned i, unsigned char value, void* bytes);
    int EncodeSuperEntrance(MapAbstraction* map, std::vector<Entry>* offsets, std::vector<unsigned char>* bytes,
                            int offset, int start, int superBlock, int index);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4FF50
int MapAbstractionBuilder::EncodeSuperEntrance(MapAbstraction* map, std::vector<Entry>* offsets,
        std::vector<unsigned char>* bytes, int offset, int start, int superBlock, int index)
{
    int edgeCount = 0;
    int childOffsets[4] = {0, blocksX, 1, blocksX + 1};
    int firstChild = FirstChildBlock(superBlock);
    int totalColumn = 0;
    int totalRow = 0;
    int entranceCount = 0;
    int childCount = 4;
    if (blocksX % 2 == 1 && firstChild % blocksX == blocksX - 1)
        childCount = 2;

    for (int i = 0; i < childCount; ++i) {
        for (int entrance = 0; entrance < map->EntranceCount(childOffsets[i] + firstChild); ++entrance) {
            int block = childOffsets[i] + firstChild;
            if (ParentEntrance(offsets, bytes, block, entrance) != index)
                continue;
            int column, row;
            map->EntranceCell(block, entrance, &column, &row);
            totalColumn += column;
            totalRow += row;
            ++entranceCount;

            std::vector<unsigned> neighbours;
            map->Neighbours(block, entrance, &neighbours);
            for (unsigned j = 0; j < neighbours.size(); ++j) {
                if (ParentBlock((unsigned short)neighbours[j]) == superBlock)
                    continue;
                const unsigned& destEntrance = neighbours[j];
                const unsigned& destBlock = neighbours[j];
                const unsigned& dest = neighbours[j];
                edgeCount += AddEdgeByte(bytes, start, edgeCount, superBlock, index, ParentBlock((unsigned short)dest),
                    ParentEntrance(offsets, bytes, (unsigned short)destBlock, destEntrance >> 16));
            }
        }
    }

    if ((int)bytes->size() < offset + 2)
        bytes->resize(offset + 2, 0);
    if (index > 0)
        WriteByte(offset + 1, (*bytes)[offset - 1] + edgeCount, bytes);
    else
        WriteByte(offset + 1, edgeCount, bytes);

    int width = (blocksX + 1) / 2;
    int column = totalColumn / entranceCount - unk40 * (superBlock % width);
    int row = totalRow / entranceCount - unk40 * (superBlock / width);
    column = (int)(16.0 * (float)column / (float)unk40);
    row = (int)((float)row * 16.0 / (float)unk40);
    WriteByte(offset, (row & 15) | (column << 4), bytes);
    return edgeCount;
}
