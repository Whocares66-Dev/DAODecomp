#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



struct FineSearch : NodeWordTable {
    int NodeState(unsigned int node);
};

}

// FUNCTION: 0x00A54B30
int Pathfinding::FineSearch::NodeState(unsigned int node) {
    unsigned int v = 0;
    this->ReadNodeWord(node, &v);
    unsigned char sign = (unsigned char)(v >> 31);
    if ((sign & 1) == 0) {
        return 2;
    }
    unsigned char c = (unsigned char)(v >> 30);
    int r = (unsigned char)~c;
    if (r & 1) {
        return 1;
    }
    return 0;
}
