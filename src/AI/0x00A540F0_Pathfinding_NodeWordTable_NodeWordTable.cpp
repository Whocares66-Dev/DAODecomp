#include <vector>
#include <set>

namespace Pathfinding {
class NodeWordTable {
public:
    std::set<unsigned int> words;
    std::vector<std::vector<unsigned int> > blocks;
    unsigned int gridWidthWords;
    int unk20;
    ~NodeWordTable();
};
}

// FUNCTION: 0x00A540F0
Pathfinding::NodeWordTable::~NodeWordTable()
{
    blocks.resize(0);
}
