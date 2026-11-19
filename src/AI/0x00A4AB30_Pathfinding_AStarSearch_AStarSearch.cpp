namespace std {
template<class T> class list {
public:
    int pad0[4];
    void _Tidy();
};
}

namespace ECBase {
struct Pair {
    void* first;
    void* second;
};

template<class K, class V> class ECHashMap {
public:
    int pad0;
    std::list<int> list4;
    Pair* buckets_first;
    Pair* buckets_last;
    Pair* buckets_end;
    int pad1[(0x40 - 0x28) / 4];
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

class AStarSearch {
public:
    int pad0;
    unsigned int* heapFirst;
    unsigned int* heapLast;
    unsigned int* heapEnd;
    ECBase::ECHashMap<unsigned int, Node> nodes;
    ~AStarSearch();
};
}

// FUNCTION: 0x00A4AB30
Pathfinding::AStarSearch::~AStarSearch()
{
    ECBase::Pair* p = this->nodes.buckets_first;
    if (p != 0) {
        delete p;
    }
    this->nodes.buckets_first = 0;
    this->nodes.buckets_last = 0;
    this->nodes.buckets_end = 0;
    this->nodes.list4._Tidy();
    unsigned int* h = this->heapFirst;
    if (h != 0) {
        delete h;
    }
    this->heapFirst = 0;
    this->heapLast = 0;
    this->heapEnd = 0;
}
