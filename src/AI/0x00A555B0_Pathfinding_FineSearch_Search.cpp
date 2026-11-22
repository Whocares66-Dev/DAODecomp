#include <Pathfinding/SearchEnvironment.h>
#include "Pathfinding/FineSearchBase.h"  // verified class header (tools/adopt.py)
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace std {
struct _Container_base {};
struct _Iterator_base {
    const _Container_base* container;
    _Iterator_base() : container(0) {}
};

template<class T> struct VectorAccess : vector<T> {
    void resize(unsigned count, T value);

    struct iterator : _Iterator_base {
        T* position;
        iterator() : position(0) {}
        iterator(T* p, const _Container_base* owner) {
            if (!(owner && ((vector<T>*)owner)->first <= p && p <= ((vector<T>*)owner)->last))
                _invalid_parameter_noinfo();
            container = owner;
            position = p;
        }
        T& operator*() const {
            if (!container) _invalid_parameter_noinfo();
            if (!(position < ((vector<T>*)container)->last)) _invalid_parameter_noinfo();
            return *position;
        }
        iterator& operator++() {
            if (!container) _invalid_parameter_noinfo();
            if (!(position < ((vector<T>*)container)->last)) _invalid_parameter_noinfo();
            ++static_cast<T* volatile&>(position);
            return *this;
        }
        bool operator==(const iterator& other) const {
            if (!(container && container == other.container)) _invalid_parameter_noinfo();
            return position == other.position;
        }
        bool operator!=(const iterator& other) const { return !(*this == other); }
    };
    iterator begin() { return iterator(this->first, (const _Container_base*)this); }
    iterator finish() { return iterator(this->last, (const _Container_base*)this); }
};
}

namespace Pathfinding {
class NodeWordTableAccess : public NodeWordTable {
public:
    void SetGridWidth(int width);
};
class FineSearch : public FineSearchBase {
public:
    bool Search(SearchEnvironment* environment, unsigned start, unsigned goal,
                std::vector<unsigned>* outPath, EC::ITimer* timer, float timeLimit, int width);
    unsigned HeapSize();
    int HeapFront();
    void HeapPop();
    void HeapPush(unsigned node, unsigned* value);
    int NodeState(unsigned node);
    void RelaxOpenNode(unsigned parent, unsigned node, SearchEnvironment* environment, unsigned goal);
    void PushOpenNode(unsigned parent, unsigned node, SearchEnvironment* environment, unsigned goal);
    void BuildPath(SearchEnvironment* environment, unsigned endNode, std::vector<unsigned>* outPath);

    int expansions;
    unsigned keptNode;
    float keptH;
    std::vector<unsigned> successors;
};
}

using namespace Pathfinding;

__forceinline unsigned clampCost(float cost) {
    unsigned value = (unsigned)(cost * 2.0);
    if (value >= 4096) value = 4095;
    return value & 8191;
}
__forceinline unsigned pack(float g, float h) {
    unsigned gq = clampCost(g);
    unsigned hq = clampCost(h);
    return ((hq | 0xfffe8000u) << 13) | (gq & 8191);
}

// FUNCTION: 0x00A555B0
bool FineSearch::Search(SearchEnvironment* environment, unsigned start, unsigned goal,
                        std::vector<unsigned>* outPath, EC::ITimer* timer, float timeLimit, int width)
{
    typedef double (__thiscall *TimerUpdate)(EC::ITimer*, float);
    ((TimerUpdate)(*(void***)timer)[1])(timer, 0.0f);
    bool keepGoing = true;
    Clear();
    ((NodeWordTableAccess*)this)->SetGridWidth(width);
    unsigned g = goal;
    unsigned st = start;
    keptNode = st;
    float h = environment->Cost(st, g, g);
    keptH = h;
    width = pack(0.0f, h);
    expansions = 0;
    ((std::VectorAccess<unsigned>*)outPath)->resize(0, 0);
    HeapPush(st, (unsigned*)&width);

    unsigned current;
    while (keepGoing) {
        current = HeapFront();
        width = current;
        HeapPop();
        ++expansions;
        if (current == goal) goto found;
        ((std::VectorAccess<unsigned>*)&successors)->resize(0, 0);
        environment->GetSuccessors(current, &successors);
        std::VectorAccess<unsigned>::iterator it;
        for (it = ((std::VectorAccess<unsigned>*)&successors)->begin(); it != ((std::VectorAccess<unsigned>*)&successors)->finish(); ++it) {
            unsigned node = *it;
            int state = NodeState(node);
            switch (state) {
            case 0: RelaxOpenNode(width, node, environment, goal); break;
            case 2: PushOpenNode(width, node, environment, goal); break;
            }
            if (timer->SinceUpdate() > timeLimit) {
                keepGoing = false;
                break;
            }
        }
        if (HeapSize() <= 0) break;
    }
    keepGoing = false;
    BuildPath(environment, keptNode, outPath);
    goto cleanup;
found:
    BuildPath(environment, current, outPath);
cleanup:
    Clear();
    return keepGoing;
}
