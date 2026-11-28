#include <xmmintrin.h>

// From src/AI/0x00A4BAA0_Pathfinding_IsObtuseTurn.cpp
namespace Pathfinding
{
bool __stdcall IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3);
}

// FUNCTION: 0x00A4BAA0
bool __stdcall Pathfinding::IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    return (y2 - y3) * (y2 - y3) + (x2 - x3) * (x2 - x3) + (y1 - y2) * (y1 - y2) + (x1 - x2) * (x1 - x2) <
           (y1 - y3) * (y1 - y3) + (x1 - x3) * (x1 - x3);
}

// From src/AI/0x00A4BB00_Pathfinding_IsObtuseTurn.cpp
namespace Pathfinding
{
int __stdcall IsObtuseTurn(float *a, float *b, float *c);
}

// FUNCTION: 0x00A4BB00
int __stdcall Pathfinding::IsObtuseTurn(float *a, float *b, float *c)
{
    float *pc = c;
    float d = (a[1] - b[1]) * (a[1] - b[1]) + (a[0] - b[0]) * (a[0] - b[0]);
    float s = (pc[1] - b[1]) * (pc[1] - b[1]) + (pc[0] - b[0]) * (pc[0] - b[0]);
    float r = (a[0] - pc[0]) * (a[0] - pc[0]) + (a[1] - pc[1]) * (a[1] - pc[1]);
    if (s + d < r)
    {
        return 1;
    }
    return 0;
}

// From src/AI/0x00A4C140_Pathfinding_IsGentleTurn.cpp
struct Vector3;

struct Point3
{
    float x, y, z;
    __forceinline Point3 &operator=(const Vector3 &direction);
};

namespace Pathfinding
{
int __stdcall IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3);
}

struct __declspec(align(16)) Vector3
{
    union {
        __m128 lanes;
        struct
        {
            float x, y, z, w;
        };
    };
    __forceinline explicit Vector3(const Point3 &point)
    {
        CopyXYZ(point);
    }
    __forceinline Vector3()
    {
    }
    __forceinline Vector3 operator-(const Vector3 &other) const;
    Vector3 &CopyXYZ(const Point3 &src);
    static Vector3 Normalized(const Vector3 &v);
};

__forceinline Vector3 Vector3::operator-(const Vector3 &other) const
{
    Vector3 diff;
    diff.lanes = _mm_sub_ps(lanes, other.lanes);
    return diff;
}

__forceinline Point3 &Point3::operator=(const ::Vector3 &v)
{
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
}

__forceinline Vector3 Difference(const Vector3 &left, const Vector3 &right)
{
    Vector3 result;
    result.lanes = _mm_sub_ps(left.lanes, _mm_load_ps(&right.x));
    return result;
}

__forceinline __m128 LoadPoint(const Point3 &p)
{
    return Vector3(p).lanes;
}

// FUNCTION: 0x00A4C140
int __stdcall Pathfinding::IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    Point3 start = {static_cast<float>(x1), static_cast<float>(y1), 0.0f};
    Point3 center = {static_cast<float>(x2), static_cast<float>(y2), 0.0f};
    Point3 end = {static_cast<float>(x3), static_cast<float>(y3), 0.0f};

    start = ::Vector3::Normalized(Difference(::Vector3(start), ::Vector3(center)));
    {
        ::Vector3 displacement;
        displacement.lanes = _mm_sub_ps(LoadPoint(end), LoadPoint(center));
        end = ::Vector3::Normalized(displacement);
    }
    ::Vector3 turn = ::Vector3(start) - ::Vector3(end);
    float lengthSquared = turn.x * turn.x + turn.y * turn.y + turn.z * turn.z;
    if (lengthSquared < 1.0f)
        return 1;
    return 0;
}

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
