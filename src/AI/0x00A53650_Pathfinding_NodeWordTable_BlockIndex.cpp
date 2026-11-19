namespace Pathfinding {
class NodeWordTable {
public:
    int pad0[7];
    unsigned int gridWidthWords;
    int BlockIndex(unsigned int node);
};
}

// FUNCTION: 0x00A53650
int Pathfinding::NodeWordTable::BlockIndex(unsigned int node)
{
    return (int)(((node >> 4) & 0xfff) * gridWidthWords + (node >> 0x14));
}
