namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    char pad0[0x40];
    V* operator[](const K* key);
};
}

namespace Pathfinding {
struct Quad { unsigned int a, b, c, d; };
struct Tail {
    unsigned int f8;
    unsigned int fC;
    unsigned short w10;
};

struct Node {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
    unsigned short w10;
};

class AStarSearch {
public:
    int pad0;
    unsigned int* heapFirst;
    unsigned int* heapLast;
    unsigned int* heapEnd;
    stdext::hash_map<unsigned int, Node> nodes;
    void HeapSiftUp(unsigned int index);
    void HeapPush(const Pathfinding::Node& input);
};
}

// FUNCTION: 0x00A53200
void Pathfinding::AStarSearch::HeapPush(const Pathfinding::Node& input)
{
    const Pathfinding::Node* src = &input;
    void* node;
    node = (void*)src->f8;
    Pathfinding::Node copy;
    *(Pathfinding::Quad*)&copy = *(Pathfinding::Quad*)src;
    copy.w10 = 0xffff;
    *this->nodes.operator[]((unsigned int*)&node) = copy;
    node = (void*)src->f8;
    ((std::vector<void*>*)this)->push_back(node);
    unsigned int* h = this->heapFirst;
    int n;
    if (h == 0) {
        n = 0;
    } else {
        n = ((int)this->heapLast - (int)h) >> 2;
    }
    this->HeapSiftUp(n - 1);
}

