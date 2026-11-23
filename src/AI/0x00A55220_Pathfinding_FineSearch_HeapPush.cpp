#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {
class FineSearch : public NodeWordTable {
public:
    void HeapPush(unsigned int node, unsigned int* value);
    void HeapSiftUp(int index);
    std::vector<unsigned int> open;
    int counter34;
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A55220
void FineSearch::HeapPush(unsigned int node, unsigned int* value)
{
    counter34++;
    WriteNodeWord(node, value);
    std::vector<unsigned int>* v = &open;
    v->push_back(node);
    int n = (int)v->size();
    HeapSiftUp(n - 1);
}
