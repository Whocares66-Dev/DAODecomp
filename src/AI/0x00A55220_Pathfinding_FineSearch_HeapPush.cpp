namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T& v);
};
}

namespace Pathfinding {
class NodeWordTable {
public:
    void WriteNodeWord(unsigned int node, unsigned int* value);
};

class FineSearch : public NodeWordTable {
public:
    void HeapPush(unsigned int node, unsigned int* value);
    void HeapSiftUp(int index);
    char pad0[0x24];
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
    int n = v->first == 0 ? 0 : (int)(v->last - v->first);
    HeapSiftUp(n - 1);
}
