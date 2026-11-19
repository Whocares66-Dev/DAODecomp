void __cdecl _invalid_parameter_noinfo();

struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    __forceinline unsigned char& operator[](unsigned int i)
    {
        if (!(i < (first == 0 ? 0u : (unsigned int)(last - first)))) {
            _invalid_parameter_noinfo();
        }
        return *(first + i);
    }
};

namespace Pathfinding {
class MapAbstraction {
public:
    int pad0[9];
    ByteVec edges;
    unsigned int BlockOffset(unsigned int index);
    int EdgesBegin(unsigned int index, unsigned int count);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4A1D0
int MapAbstraction::EdgesBegin(unsigned int index, unsigned int count)
{
    if (count == 0) {
        return 0;
    }
    unsigned int pos = BlockOffset(index) + count * 2 - 1;
    return edges[pos];
}
