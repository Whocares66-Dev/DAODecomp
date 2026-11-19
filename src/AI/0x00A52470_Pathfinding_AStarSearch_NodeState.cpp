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
    unsigned int w10;
};

struct Quad {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
};

class AStarSearch {
public:
    char pad0[0x10];
    ECBase::ECHashMap<unsigned int, Node> nodes;
    int NodeState(Node* out);
};
}

// FUNCTION: 0x00A52470
int Pathfinding::AStarSearch::NodeState(Node* out)
{
    unsigned int key = out->f8;
    Node* p = this->nodes.Find(key);
    Node n = *p;
    if ((short)n.w10 != -2) {
        Pathfinding::Quad q = *(Pathfinding::Quad*)&n;
        *(Pathfinding::Quad*)out = q;
        return (short)n.w10 == -1;
    }
    return 2;
}
