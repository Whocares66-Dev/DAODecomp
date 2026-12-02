#include <xmmintrin.h>

// From src/AI/0x00A455C0_Pathfinding_Grid_CanStep.cpp
namespace Pathfinding
{
struct Grid
{
    char pad0[0x20];
    int columns; // +0x20
    unsigned char CellKind(unsigned row, unsigned column);
    float CellHeightDifference(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
    int CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
};
} // namespace Pathfinding

// FUNCTION: 0x00A455C0
int Pathfinding::Grid::CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn)
{
    unsigned char kind = CellKind(fromRow, fromColumn);
    if (kind < 9)
    {
        kind = CellKind(toRow, toColumn);
        if (kind < 8)
        {
            float h = CellHeightDifference(fromRow, fromColumn, toRow, toColumn);
            if (h <= 0.5f)
            {
                return 1;
            }
        }
    }
    return 0;
}

// From src/AI/0x00A555B0_Pathfinding_FineSearch_Search.cpp
#include <Pathfinding/SearchEnvironment.h>
#include "Pathfinding/FineSearchBase.h" // verified class header (tools/adopt.py)
#include "EC/ITimer.h"                  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding
{
// Preserve the checked iterator and volatile increment emitted by the original.
template <class T> struct VectorAccess : std::vector<T>
{

    struct iterator : std::_Iterator_base
    {
        T *position;
        iterator() : position(0)
        {
        }
        iterator(T *p, const std::_Container_base *owner)
        {
            if (!(owner && ((const VectorAccess *)owner)->_Myfirst <= p && p <= ((const VectorAccess *)owner)->_Mylast))
                _invalid_parameter_noinfo();
            _Mycont = owner;
            position = p;
        }
        T &operator*() const
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            return *position;
        }
        iterator &operator++()
        {
            if (!_Mycont)
                _invalid_parameter_noinfo();
            if (!(position < ((const VectorAccess *)_Mycont)->_Mylast))
                _invalid_parameter_noinfo();
            ++static_cast<T *volatile &>(position);
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(_Mycont && _Mycont == other._Mycont))
                _invalid_parameter_noinfo();
            return position == other.position;
        }
        bool operator!=(const iterator &other) const
        {
            return !(*this == other);
        }
    };
    iterator begin()
    {
        return iterator(this->_Myfirst, (const std::_Container_base *)this);
    }
    iterator finish()
    {
        return iterator(this->_Mylast, (const std::_Container_base *)this);
    }
};
} // namespace Pathfinding

namespace Pathfinding
{
class FineSearch : public FineSearchBase
{
  public:
    bool Search(SearchEnvironment *environment, unsigned start, unsigned goal, std::vector<unsigned> *outPath,
                EC::ITimer *timer, float timeLimit, int width);
    unsigned HeapSize();
    int HeapFront();
    void HeapPop();
    void HeapPush(unsigned node, unsigned *value);
    int NodeState(unsigned node);
    void RelaxOpenNode(unsigned parent, unsigned node, SearchEnvironment *environment, unsigned goal);
    void PushOpenNode(unsigned parent, unsigned node, SearchEnvironment *environment, unsigned goal);
    void BuildPath(SearchEnvironment *environment, unsigned endNode, std::vector<unsigned> *outPath);

    int expansions;
    unsigned keptNode;
    float keptH;
    std::vector<unsigned> successors;
};
} // namespace Pathfinding

using namespace Pathfinding;

__forceinline unsigned clampCost(float cost)
{
    unsigned value = (unsigned)(cost * 2.0);
    if (value >= 4096)
        value = 4095;
    return value & 8191;
}
__forceinline unsigned pack(float g, float h)
{
    unsigned gq = clampCost(g);
    unsigned hq = clampCost(h);
    return ((hq | 0xfffe8000u) << 13) | (gq & 8191);
}

// FUNCTION: 0x00A555B0
bool FineSearch::Search(SearchEnvironment *environment, unsigned start, unsigned goal, std::vector<unsigned> *outPath,
                        EC::ITimer *timer, float timeLimit, int width)
{
    typedef double(__thiscall * TimerUpdate)(EC::ITimer *, float);
    ((TimerUpdate)(*(void ***)timer)[1])(timer, 0.0f);
    bool keepGoing = true;
    Clear();
    SetGridWidth(width);
    unsigned g = goal;
    unsigned st = start;
    keptNode = st;
    float h = environment->Cost(st, g, g);
    keptH = h;
    width = pack(0.0f, h);
    expansions = 0;
    ((VectorAccess<unsigned> *)outPath)->resize(0, 0);
    HeapPush(st, (unsigned *)&width);

    unsigned current;
    while (keepGoing)
    {
        current = HeapFront();
        width = current;
        HeapPop();
        ++expansions;
        if (current == goal)
            goto found;
        ((VectorAccess<unsigned> *)&successors)->resize(0, 0);
        environment->GetSuccessors(current, &successors);
        VectorAccess<unsigned>::iterator it;
        for (it = ((VectorAccess<unsigned> *)&successors)->begin();
             it != ((VectorAccess<unsigned> *)&successors)->finish(); ++it)
        {
            unsigned node = *it;
            int state = NodeState(node);
            switch (state)
            {
            case 0:
                RelaxOpenNode(width, node, environment, goal);
                break;
            case 2:
                PushOpenNode(width, node, environment, goal);
                break;
            }
            if (timer->SinceUpdate() > timeLimit)
            {
                keepGoing = false;
                break;
            }
        }
        if (HeapSize() <= 0)
            break;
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
