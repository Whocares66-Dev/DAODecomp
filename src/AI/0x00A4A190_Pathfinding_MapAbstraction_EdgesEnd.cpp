#include <vector>

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
class MapAbstraction {
public:
    int pad0[8];
    std::vector<unsigned char> memory;
    unsigned int BlockOffset(unsigned int index);
    int EdgesEnd(int block, int offset);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A4A190
int MapAbstraction::EdgesEnd(int block, int offset)
{
    int idx = (int)(BlockOffset(block) + 1 + offset * 2);
    unsigned char b = memory[idx];
    return b;
}
