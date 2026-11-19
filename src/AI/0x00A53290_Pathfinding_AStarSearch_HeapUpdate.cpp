namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    V* Find(const K& key);
};
}

namespace Pathfinding {
struct Node {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
    unsigned short w10;
};

class AStarSearch {
public:
    char pad0[0x10];
    ECBase::ECHashMap<unsigned int, Node> nodes;
    void HeapSiftUp(unsigned int index);
    void HeapUpdate(Node* node);
};
}

// FUNCTION: 0x00A53290
void Pathfinding::AStarSearch::HeapUpdate(Node* node)
{
    unsigned int key = node->f8;
    Node* dst = this->nodes.Find(key);
    dst->f0 = node->f0;
    dst->f4 = node->f4;
    dst->f8 = node->f8;
    dst->fC = node->fC;
    this->HeapSiftUp(dst->w10);
}
