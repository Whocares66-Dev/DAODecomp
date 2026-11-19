namespace Pathfinding {
struct Node {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
    unsigned int w10;
};

struct Quad {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad0;
    char pad1[0x40 - 4];
    V* operator[](unsigned int key);
};
}

namespace Pathfinding {
class AStarSearch {
public:
    int pad0;
    unsigned int* heapFirst;
    unsigned int* heapLast;
    unsigned int* heapEnd;
    stdext::hash_map<unsigned int, Node> nodes;
    Quad* HeapFront(Quad* out);
};
}

void FUN_008E11F2();

// FUNCTION: 0x00A531B0
Pathfinding::Quad* Pathfinding::AStarSearch::HeapFront(Pathfinding::Quad* __restrict out)
{
    int count = 0;
    if (this->heapFirst != 0) {
        count = ((int)this->heapLast - (int)this->heapFirst) >> 2;
    }
    if (count == 0) {
        FUN_008E11F2();
    }
    unsigned int key = (unsigned int)this->heapFirst;
    Pathfinding::Node* n = this->nodes[key];
    *out = *(Pathfinding::Quad*)n;
    return out;
}
