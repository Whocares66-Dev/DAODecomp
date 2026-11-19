// Candidate for 0x00A53670 Pathfinding::NodeWordTable::CellInBlock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Pathfinding {
class NodeWordTable {
public:
    static int __stdcall CellInBlock(unsigned int node);
};
}

// FUNCTION: 0x00A53670
int __stdcall Pathfinding::NodeWordTable::CellInBlock(unsigned int node)
{
    return (int)(((node >> 0x10) & 0xf) + (node & 0xf) * 0x10);
}
