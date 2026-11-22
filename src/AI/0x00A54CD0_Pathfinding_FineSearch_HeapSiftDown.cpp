void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    int unk0; T* first; T* last; T* end;
};
}
namespace Pathfinding {
class NodeWordTable {
public:
    unsigned& NodeWordRef(unsigned v);
};
class FineSearch : public NodeWordTable {
public:
    void HeapSiftDown(unsigned index);

        __declspec(noinline) bool HeapNodeWorse(const unsigned& a, const unsigned& b) const {
            float ag = (a & 0x1fff) * 0.5f, bg = (b & 0x1fff) * 0.5f;
            float af = ((a >> 13) & 0x1fff) * 0.5f + ag, bf = ((b >> 13) & 0x1fff) * 0.5f + bg;
            return af > bf + 0.001f || (!(af + 1e-7f < bf) && af - 1e-7f <= bf && ag < bg - 0.001f);
        }
    __forceinline bool worse(const unsigned& a, const unsigned& b, unsigned& index) {
        FineSearch& cmp = *(FineSearch*)&index;
        return cmp.HeapNodeWorse(NodeWordRef(a), NodeWordRef(b));
    }
    int pad0[9];
    std::vector<unsigned> heap;
};
}
using namespace Pathfinding;

// FUNCTION: 0x00A54CD0
void FineSearch::HeapSiftDown(unsigned index)
{
    unsigned left = 2 * index + 1;
    unsigned right = 2 * index + 2;
    if (left >= heap.size()) return;
    unsigned child;
    if (right >= heap.size()) child = left;
    else child = worse(heap[left], heap[right], index) ? right : left;
    if (worse(heap[index], heap[child], index)) {
        unsigned saved = heap[index];
        heap[index] = heap[child];
        heap[child] = saved;
        HeapSiftDown(child);
    }
}



