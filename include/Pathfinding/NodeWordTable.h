#pragma once
#include <map>
#include <vector>

namespace Pathfinding
{
struct NodeWord
{
    unsigned int bits;
};

class NodeWordTable
{
  public:
    NodeWordTable();
    ~NodeWordTable();
    void SetGridWidth(int width);
    int BlockIndex(unsigned int node);
    int CellInBlock(unsigned int node);
    void Clear();
    void ReadNodeWord(unsigned int node, unsigned int *out);
    unsigned int &NodeWordRef(unsigned int node);
    unsigned int &WordAt(unsigned int node); // 0x00A54B70
    void WriteNodeWord(unsigned int node, unsigned int *value);

    std::map<unsigned int, int> words;
    std::vector<std::vector<NodeWord> > blocks;
    unsigned int gridWidthWords;
    int nextFreeBlock;
};
} // namespace Pathfinding
