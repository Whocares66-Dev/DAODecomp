// Candidate for 0x00A53640 Pathfinding::NodeWordTable::SetGridWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Pathfinding {
class NodeWordTable {
public:
    int pad0[7];
    unsigned int gridWidthWords;
    void SetGridWidth(int width);
};
}

// FUNCTION: 0x00A53640
void Pathfinding::NodeWordTable::SetGridWidth(int width)
{
    gridWidthWords = (unsigned int)(width + 0xf) >> 4;
}
