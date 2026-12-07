#include "PCH/AIPCH.h"
#include "Pathfinding/Pathfinder.h"

#include "Pathfinding/AreaGridMap.h"
#include "Math/Vector3f.h"
#include "Pathfinding/MapAbstractionSearchEnvironment.h"
#include "Pathfinding/MapSuperAbstractionSearchEnvironment.h"

#include "Pathfinding/MapSearchEnvironment.h"

extern template void std::vector<unsigned int>::resize(size_type, unsigned int);
extern template void std::vector<unsigned int>::push_back(const unsigned int &);

namespace
{

__forceinline Pathfinding::Grid *GridFor(const Pathfinding::AreaGridEntry *entry)
{
    return entry->grid;
}

// The march uses this storage for its direction, then for the ring traversal.
union __declspec(align(16)) StraightWalkScratch {
    struct Direction
    {
        float x, y, z, w;
    } direction;
    int ring[8];
};

__forceinline float Length(StraightWalkScratch::Direction direction)
{
    Math::Vector4f point;
    point.v = *reinterpret_cast<__m128 *>(&direction);
    return sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
}

__forceinline void CopyCoordinates(Math::Vector4f &out, const float *point)
{
    out.x = point[0];
    out.y = point[1];
    out.z = point[2];
}

struct __declspec(align(16)) AlignedWaypoint
{
    Vector3 point;
    __forceinline explicit AlignedWaypoint(Vector3 &source)
    {
        point.CopyXYZ(&source);
    }
    __forceinline const float *Coordinates() const
    {
        return &point.x;
    }
};

__forceinline __m128 Lanes(const AlignedWaypoint &waypoint)
{
    return *reinterpret_cast<const __m128 *>(waypoint.Coordinates());
}

// The three subtractions of IsGentleTurn 0x00A4C140 differ only in how each side is read; the order of the
// operand loads in the original needs these three forms.
__forceinline __m128 Difference(const AlignedWaypoint &left, const AlignedWaypoint &right)
{
    return _mm_sub_ps(_mm_load_ps(left.Coordinates()), _mm_load_ps(right.Coordinates()));
}

__forceinline __m128 DifferenceFromLanes(const AlignedWaypoint &left, const AlignedWaypoint &right)
{
    return _mm_sub_ps(Lanes(left), _mm_load_ps(right.Coordinates()));
}

__forceinline __m128 DifferenceOfLanes(const AlignedWaypoint &left, const AlignedWaypoint &right)
{
    return _mm_sub_ps(Lanes(left), Lanes(right));
}

__forceinline void AssignXYZ(Vector3 &out, const Vector3f &v)
{
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

__forceinline int RangeCount(const ECBase::ECDynArray<Pathfinding::Waypoint> &points)
{
    int first = (int)points.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return ((int)points.RawLast() - first) / 12;
}

__forceinline int WaypointCount(const ECBase::ECDynArray<Pathfinding::Waypoint> &waypoints)
{
    int first = (int)waypoints.RawFirst();
    int count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = ((int)waypoints.RawLast() - first) / 12;
    }
    return count;
}

__forceinline int RecountWaypoints(const ECBase::ECDynArray<Pathfinding::Waypoint> &points)
{
    if (points.RawFirst() == 0)
        return 0;
    return ((int)points.RawLast() - (int)points.RawFirst()) / 12;
}

} // namespace

// FUNCTION: 0x00A4BA70
int Pathfinding::Pathfinder::ShouldCollapseTail(Path *s, Path **)
{
    int d = s->cornersCutThroughIndex - s->smoothingStartIndex;
    if (d > 5 || s->cornersCutThroughIndex == s->smoothedThroughIndex)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x00A4BAA0
bool Pathfinding::Pathfinder::IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    return (y2 - y3) * (y2 - y3) + (x2 - x3) * (x2 - x3) + (y1 - y2) * (y1 - y2) + (x1 - x2) * (x1 - x2) <
           (y1 - y3) * (y1 - y3) + (x1 - x3) * (x1 - x3);
}

// FUNCTION: 0x00A4BB00
int Pathfinding::Pathfinder::IsObtuseTurn(float *a, float *b, float *c)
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

// FUNCTION: 0x00A4BB80
bool Pathfinding::Pathfinder::CanWalkStraight(const float *from, const float *to, char flagA, char ignoreCounter)
{
    __declspec(align(16)) Math::Vector4f cur;
    __declspec(align(16)) Math::Vector4f fromV;
    __declspec(align(16)) Math::Vector4f toV;
    CopyCoordinates(fromV, from);
    cur.v = fromV.v;
    CopyCoordinates(toV, to);

    StraightWalkScratch temporary;
    StraightWalkScratch::Direction &delta = temporary.direction;
    *reinterpret_cast<__m128 *>(&delta) = _mm_sub_ps(toV.v, cur.v);
    volatile float len = Length(delta);
    if (areaGrid == 0)
    {
        return false;
    }
    Grid *g = GridFor(static_cast<AreaGridEntry *>(areaGrid));
    bool smallEnough = true;
    if (!(moverSize > g->cellSize))
        smallEnough = false;
    float cell = g->cellSize;
    float half = cell * 0.5;
    __declspec(align(16)) Math::Vector4f n;
    n.v = *reinterpret_cast<__m128 *>(&delta);
    float step = half / len;
    n.z = 0.0f;
    Vector3 *dir = Vector3::Normalized(reinterpret_cast<Vector3 *>(&delta), reinterpret_cast<const Vector3 *>(&n));
    Math::Vector4f &sv = n;
    sv.x = half * dir->x;
    sv.y = dir->y * half;
    sv.z = half * dir->z;

    int row = g->RowOfPoint((float *)&cur);
    int col = g->ColumnOfPoint((float *)&cur);
    float acc = 0.0f;
    int prevRow = row;
    int prevCol = col;
    int cnt = 0;
    int cells[9];
    cells[0] = 0;
    cells[1] = 0;
    cells[2] = 0;
    cells[3] = 0;
    cells[4] = 0;
    cells[5] = 0;
    cells[6] = 0;
    cells[7] = 0;
    cells[8] = 0;

    while (acc <= 1.0f)
    {
        if (ignoreCounter == 0)
        {
            if (g->CellCounter(row, col) != 0)
                return false;
        }
        for (int a = -1; a <= 1; ++a)
        {
            for (int b = -1; b <= 1; ++b)
            {
                unsigned char kind = g->CellKind(row + a, b + col);
                if (kind < 8 && kind != 7)
                {
                    if (kind == 6)
                    {
                        if (flag0C0 == 0)
                        {
                            if (flagA == 0)
                                goto blocked;
                        }
                    }
                    else if (kind == 5 && flag0C0 != 0)
                    {
                        if (flagA == 0)
                            goto blocked;
                    }
                }
                else
                {
                blocked:
                    if (smallEnough)
                        return false;
                    if (a == 0 && b == 0)
                        return false;
                    cells[b + a * 3 + 4] = cells[b + a * 3 + 4] + 1;
                    cnt = cnt + 1;
                }
            }
        }
        float hd = g->CellHeightDifference(prevRow, prevCol, row, col);
        if (hd > 0.5f)
            return false;

        prevRow = row;
        prevCol = col;
        cur.v = _mm_add_ps(sv.v, cur.v);
        row = g->RowOfPoint((float *)&cur);
        col = g->ColumnOfPoint((float *)&cur);
        acc = acc + step;
    }

    if (cnt != 0)
    {
        int *ring = temporary.ring;
        ring[0] = 0;
        ring[1] = 1;
        ring[2] = 2;
        ring[3] = 5;
        ring[4] = 8;
        ring[5] = 7;
        ring[6] = 6;
        ring[7] = 3;

        int run = 0;
        for (int i = 0; i < 12; ++i)
        {
            int idx = ring[i % 8];
            if (cells[idx] == 0)
            {
                run = run + 1;
                if (run > 3)
                    return false;
            }
            else
            {
                run = 0;
            }
        }
    }
    return true;
}

// FUNCTION: 0x00A4BF00
float Pathfinding::Pathfinder::Distance2D(float *a, float *b)
{
    static float s_sqrt2 = sqrt(2.0f);
    float d0 = a[0] - b[0];
    float dx = (float)fabs(d0);
    float d1 = a[1] - b[1];
    float dy = (float)fabs(d1);
    if (!(dy > dx + 9.999999974752427e-07) && dx - 9.999999974752427e-07 <= dy)
        return dx * s_sqrt2;
    if (!(0.0 > dx + 9.999999974752427e-07) && dx - 9.999999974752427e-07 <= 0.0)
        return dy;
    if (!(0.0 > dy + 9.999999974752427e-07) && dy - 9.999999974752427e-07 <= 0.0)
        return dx;
    double s = dy;
    s *= s;
    s += (double)dx * dx;
    return (float)sqrt((float)s);
}

// FUNCTION: 0x00A4C020
int Pathfinding::Pathfinder::IsFartherThan2D(float *a, float *b, float r)
{
    float dx = fabsf(a[0] - b[0]);
    float dy = fabsf(a[1] - b[1]);
    if (dx * dx + dy * dy > r * r)
        return 1;
    return 0;
}

// FUNCTION: 0x00A4C090
float Pathfinding::Pathfinder::OctileDistance2D(float *a, float *b)
{
    static unsigned s_guard;
    static float s_sqrt2;
    if ((s_guard & 1) == 0)
    {
        s_guard |= 1;
        volatile float t = (float)sqrt(2.0);
        s_sqrt2 = t;
    }
    float dx = fabs(a[0] - b[0]);
    float dy = fabs(a[1] - b[1]);
    if (dx > dy)
        return (dx - dy) + dy * s_sqrt2;
    return (dy - dx) + s_sqrt2 * dx;
}

// FUNCTION: 0x00A4C140
int Pathfinding::Pathfinder::IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    Vector3 start(static_cast<float>(x1), static_cast<float>(y1), 0.0f);
    Vector3 center(static_cast<float>(x2), static_cast<float>(y2), 0.0f);
    Vector3 end(static_cast<float>(x3), static_cast<float>(y3), 0.0f);

    AssignXYZ(start,
              Vector3::Normalized(Vector3f(DifferenceFromLanes(AlignedWaypoint(start), AlignedWaypoint(center)))));
    AssignXYZ(end, Vector3::Normalized(Vector3f(DifferenceOfLanes(AlignedWaypoint(end), AlignedWaypoint(center)))));
    Vector3f turn(Difference(AlignedWaypoint(start), AlignedWaypoint(end)));
    float lengthSquared = turn.x * turn.x + turn.y * turn.y + turn.z * turn.z;
    if (lengthSquared < 1.0f)
        return 1;
    return 0;
}

// FUNCTION: 0x00A4C2A0
int Pathfinding::Pathfinder::Collapse(Path *path, int first, int last)
{
    Pathfinding::Path *p = path;
    int n = last - first;
    if (n < 2)
    {
        return 0;
    }
    __declspec(align(16)) Vector3 local_30;
    __declspec(align(16)) Vector3 local_20;
    local_30.CopyXYZ(p->GetWaypoint(last));
    local_20.CopyXYZ(p->GetWaypoint(first));
    bool canWalk = this->CanWalkStraight(&local_20.x, &local_30.x, 0, 0);
    if (canWalk)
    {
        if (n - 1 > 0)
        {
            int k = n - 1;
            do
            {
                p->RemoveWaypoint(first + 1);
                k = k - 1;
            } while (k != 0);
        }
        float twice = this->smoothingSize + this->smoothingSize;
        if (IsFartherThan2D((float *)p->GetWaypoint(first), (float *)p->GetWaypoint(first + 1), twice) != 0)
        {
            int cnt = (int)(Distance2D((float *)p->GetWaypoint(first), (float *)p->GetWaypoint(first + 1)) /
                            this->smoothingSize);
            float *w1 = (float *)p->GetWaypoint(first + 1);
            float *w0 = (float *)p->GetWaypoint(first);
            if (cnt > 0)
            {
                float denom = (float)(cnt + 1);
                int i = 1;
                int c = cnt;
                do
                {
                    local_30.x = w1[0] - ((float)i * (w1[0] - w0[0])) / denom;
                    local_30.y = w1[1] - ((w1[1] - w0[1]) * (float)i) / denom;
                    local_30.z = w1[2] - ((w1[2] - w0[2]) * (float)i) / denom;
                    p->InsertWaypoint(&local_30.x, first + 1);
                    i = i + 1;
                    c = c - 1;
                } while (c != 0);
            }
            last = last - cnt;
        }
        return (last - first) - 1;
    }
    else
    {
        int mid = last - n / 2;
        int r1 = this->Collapse(path, first, mid);
        int r2 = this->Collapse(path, mid - r1, last - r1);
        return r2 + r1;
    }
}

// FUNCTION: 0x00A4C4A0
bool Pathfinding::Pathfinder::IsSmoothingDone(Path *pathSearch, Path **pathSearchHolder)
{
    if (pathSearch->routeSearchDone != 0)
    {
        Path *path = *pathSearchHolder;
        if (path->farGoal == 0)
        {
            int n = (int)*static_cast<Pathfinding::Waypoint *volatile *>(&path->waypoints.RawFirstRef());
            if (n == 0)
                n = 0;
            else
                n = ((int)path->waypoints.RawLast() - n) / 12;
            if (pathSearch->smoothedThroughIndex >= n - 1)
            {
                n = (int)*static_cast<Pathfinding::Waypoint *volatile *>(&path->waypoints.RawFirstRef());
                if (n == 0)
                    n = 0;
                else
                    n = ((int)path->waypoints.RawLast() - n) / 12;
                if (pathSearch->cornersCutThroughIndex >= n - 1)
                {
                    return true;
                }
            }
        }
        else
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A4C520
bool Pathfinding::Pathfinder::NeedsSmoothing(Path *self, Path **data)
{
    if (self->routeSearchDone != 0)
    {
        return true;
    }
    const ECBase::ECDynArray<Pathfinding::Waypoint> *points = &(*data)->waypoints;
    int first = (int)points->RawFirst();
    int n;
    if (first == 0)
    {
        n = 0;
    }
    else
    {
        n = ((int)points->RawLast() - first) / 12;
    }
    if (n - self->smoothingStartIndex >= 2)
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x00A4C580
int Pathfinding::Pathfinder::CanCornerPass(Path *self, Path **data)
{
    if (self->smoothedThroughIndex - self->smoothingStartIndex <= 2)
    {
        const ECBase::ECDynArray<Pathfinding::Waypoint> *points = &(*data)->waypoints;
        int first = (int)points->RawFirst();
        int n;
        if (first == 0)
        {
            n = 0;
        }
        else
        {
            n = ((int)points->RawLast() - first) / 12;
        }
        if (self->smoothedThroughIndex < n - 1)
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x00A4C5E0
int Pathfinding::Pathfinder::CollapseTail(Path *state, Path **holder)
{
    int r = Collapse(*holder, state->smoothedThroughIndex, state->collapseEndIndex);
    state->collapseEndIndex -= r;
    int v = state->collapseEndIndex;
    state->smoothedThroughIndex = v;
    state->cornersCutThroughIndex = (state->cornersCutThroughIndex < v) ? state->cornersCutThroughIndex : v;
    return 3;
}

// FUNCTION: 0x00A4C630
void Pathfinding::Pathfinder::AppendCellPath(Path *state, Path *path, std::vector<unsigned int> &cells, int cut,
                                             bool firstLeg)
{
    if (areaGrid == 0)
    {
        return;
    }
    Grid *grid = GridFor(static_cast<AreaGridEntry *>(areaGrid));
    int count = cells.size();
    unsigned int start = 0;
    if (firstLeg)
    {
        start = 1;
    }
    for (unsigned int i = start; i < cells.size() - 1 - cut; ++i)
    {
        unsigned int column = cells[count - i - 1] >> 16;
        Math::Vector4f position;
        int row = (unsigned short)cells[count - i - 1];
        float *result = grid->CellPosition(&position.x, row, column, false, 0);
        Waypoint waypoint;
        waypoint.x = result[0];
        waypoint.y = result[1];
        waypoint.z = result[2];
        path->AddWaypoint(waypoint);
        if (path->GetPointCount() > 1)
        {
            state->tailLength = Distance2D((float *)path->GetWaypoint(path->GetPointCount() - 1),
                                           (float *)path->GetWaypoint(path->GetPointCount() - 2)) +
                                state->tailLength;
        }
    }
}

// FUNCTION: 0x00A4C790
int Pathfinding::Pathfinder::Smooth(Path *path, int first, int last)
{
    if (last - first < 2)
    {
        return 0;
    }
    Path *p = path;
    float d = Distance2D((float *)p->GetWaypoint(first), (float *)p->GetWaypoint(first + 1));
    for (int i = first + 2; i <= last; ++i)
    {
        d = d + Distance2D((float *)p->GetWaypoint(i - 1), (float *)p->GetWaypoint(i));
        float direct = OctileDistance2D((float *)p->GetWaypoint(first), (float *)p->GetWaypoint(i));
        if (d + 0.25 < direct || !(d - 0.25 <= direct))
        {
            int c = Collapse(path, first, i);
            return Smooth(path, i - c, last - c) + c;
        }
    }
    return Collapse(path, first, last);
}

// FUNCTION: 0x00A4C8A0
void Pathfinding::Pathfinder::ComputeTailLength(Path *state, Pathfinding::Path *path)
{
    int i = state->smoothedThroughIndex;
    int first = (int)path->waypoints.RawFirst();
    int count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = ((int)path->waypoints.RawLast() - first) / 12;
    }
    int last = count - 1;
    float total = 0.0f;
    i = i + 1;
    while (i <= last)
    {
        total = this->Distance2D((float *)path->GetWaypoint(i - 1), (float *)path->GetWaypoint(i)) + total;
        ++i;
    }
    state->tailLength = total;
}

// FUNCTION: 0x00A4C930
void Pathfinding::Pathfinder::CutCorner(Path *path, int i0, int i1, int i2, float size, int *outAdded, int *outChanged)
{
    int count = (int)path->waypoints.InlineSize();
    if (i0 < 0 || i1 < 0 || i2 < 0 || i0 >= count || i1 >= count || i2 >= count)
    {
        return;
    }
    *outChanged = 0;
    int skipA = 0;
    int skipC = 0;
    *outAdded = 0;

    Vector3 na, nc, c, a, b;
    float *p = (float *)path->GetWaypoint(i0);
    a.x = p[0];
    a.y = p[1];
    a.z = p[2];
    p = (float *)path->GetWaypoint(i1);
    b.x = p[0];
    b.y = p[1];
    b.z = p[2];
    p = (float *)path->GetWaypoint(i2);
    c.x = p[0];
    c.y = p[1];
    c.z = p[2];

    if (!IsFartherThan2D(&a.x, &b.x, 0.0f))
    {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }
    if (!IsFartherThan2D(&c.x, &b.x, 0.0f))
    {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }
    if (!IsFartherThan2D(&a.x, &c.x, 0.5f))
    {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }

    if (fabsf((b.y - a.y) * (c.x - b.x) - (c.y - b.y) * (b.x - a.x)) < 0.01)
    {
        if (!IsFartherThan2D(&a.x, &c.x, smoothingSize))
        {
            path->RemoveWaypoint(i1);
            *outChanged = 1;
        }
        return;
    }

    float twoSize = size + size;
    if (IsFartherThan2D(&a.x, &b.x, twoSize))
    {
        na.x = a.x - (a.x - b.x) * 0.5;
        na.y = a.y - (a.y - b.y) * 0.5;
        na.z = a.z - (a.z - b.z) * 0.5;
        a.x = na.x;
        a.y = na.y;
        a.z = na.z;
    }
    else
    {
        skipA = 1;
    }

    if (IsFartherThan2D(&c.x, &b.x, twoSize))
    {
        nc.x = c.x - (c.x - b.x) * 0.5;
        nc.y = c.y - (c.y - b.y) * 0.5;
        nc.z = c.z - (c.z - b.z) * 0.5;
        c.x = nc.x;
        c.y = nc.y;
        c.z = nc.z;
    }
    else
    {
        skipC = 1;
    }

    if (!CanWalkStraight(AlignedWaypoint(a).Coordinates(), AlignedWaypoint(c).Coordinates(), 0, 0))
    {
        if (!static_cast<char>(IsObtuseTurn(&a.x, &b.x, &c.x)))
        {
            Vector3 p1 = b;
            float d = Distance2D(&a.x, &b.x);
            if (!(d < 0.55f))
            {
                if (d != 0.0f)
                {
                    d = (float)((d - 0.5) / d);
                }
                p1.x = a.x + (b.x - a.x) * d;
                p1.y = a.y + (b.y - a.y) * d;
                d = Distance2D(&b.x, &c.x);
                if (!(d < 0.55f))
                {
                    if (d != 0.0f)
                    {
                        d = (float)((d - 0.5) / d);
                    }
                    b.x = b.x + (c.x - b.x) * d;
                    b.y = b.y + (c.y - b.y) * d;
                    path->SetWaypoint(&b.x, i1);
                    path->InsertWaypoint(&p1.x, i1);
                    *outAdded = 1;
                }
            }
        }
    }
    else
    {
        bool changed = false;
        *outChanged = 1;
        if (!skipA)
        {
            path->SetWaypoint(&na.x, i1);
            *outAdded = *outAdded + 1;
            changed = true;
        }
        if (!skipC)
        {
            if (!changed)
            {
                path->SetWaypoint(&nc.x, i1);
                changed = true;
            }
            else
            {
                path->InsertWaypoint(&nc.x, *outAdded + i2 - 1);
            }
            *outAdded = *outAdded + 1;
        }
        if (!changed)
        {
            path->RemoveWaypoint(i1);
        }
    }
}

// FUNCTION: 0x00A4CE40
int Pathfinding::Pathfinder::SmoothWindow(Path *s, Path **holder)
{
    Pathfinding::Path *path = *holder;
    int n = (int)path->waypoints.RawFirst();
    if (n != 0)
    {
        n = ((int)path->waypoints.RawLast() - n) / 12;
    }
    int first = s->smoothedThroughIndex;
    int last = first + 10;
    if (last >= n - 1)
    {
        int c = (int)*static_cast<Pathfinding::Waypoint *volatile *>(&path->waypoints.RawFirstRef());
        if (c != 0)
        {
            c = ((int)path->waypoints.RawLast() - c) / 12;
        }
        last = c - 1;
    }
    int removed;
    s->collapseEndIndex = s->smoothedThroughIndex =
        (removed = Smooth(path, first, last), s->tailLength = -1.0f, last - removed);
    s->cornersCutThroughIndex =
        s->cornersCutThroughIndex < s->smoothedThroughIndex ? s->cornersCutThroughIndex : s->smoothedThroughIndex;
    return 3;
}

// FUNCTION: 0x00A4CEE0
bool Pathfinding::Pathfinder::TailCollapsible(Path *s, Path **holder)
{
    if (s->routeSearchDone)
    {
        Path *p = *holder;
        if (s->smoothedThroughIndex < WaypointCount(p->waypoints) - 1)
        {
            s->collapseEndIndex = WaypointCount(p->waypoints) - 1;
            return true;
        }
    }
    ComputeTailLength(s, *holder);
    float d = OctileDistance2D((float *)(*holder)->GetWaypoint(s->smoothedThroughIndex),
                               (float *)(*holder)->GetWaypoint(WaypointCount((*holder)->waypoints) - 1));
    float t = s->tailLength;
    if (!(t + 0.25 < d) && d >= t - 0.25)
    {
        s->collapseEndIndex = WaypointCount((*holder)->waypoints) - 1;
        return false;
    }
    return true;
}

// FUNCTION: 0x00A4D030
int Pathfinding::Pathfinder::CutCornersInWindow(Path *state, Path *path, float size, unsigned char *outMore)
{
    int total = 0;
    int count = RecountWaypoints(path->waypoints);
    int endIdx = state->smoothedThroughIndex;
    if (count < endIdx)
    {
        endIdx = RecountWaypoints(path->waypoints);
    }
    if (endIdx - state->smoothingStartIndex - 1 > 10)
    {
        endIdx = state->smoothingStartIndex + 11;
        *outMore = 1;
        total = 0;
    }
    for (int i = state->smoothingStartIndex + 1; i < endIdx - 1; i++)
    {
        int changed;
        int added;
        CutCorner(path, i - 1, i, i + 1, size, &added, &changed);
        i += added;
        total += added + changed;
        if (endIdx >= path->GetPointCount())
        {
            endIdx = path->GetPointCount();
        }
    }
    return total;
}

// FUNCTION: 0x00A4D110
int Pathfinding::Pathfinder::CornerPass(Path *s, Path **holder)
{
    int before = RangeCount((*holder)->waypoints);
    static const float s_cutCornerSize = 1.5f;
    int more = CutCornersInWindow(s, *holder, s_cutCornerSize, (unsigned char *)&more);
    s->cornerPassCount = s->cornerPassCount + 1;
    s->smoothedThroughIndex = s->smoothedThroughIndex + (RangeCount((*holder)->waypoints) - before);
    s->collapseEndIndex = s->collapseEndIndex + (RangeCount((*holder)->waypoints) - before);
    if (more == 0 || 10 < s->cornerPassCount)
    {
        s->cornersCutThroughIndex = s->cornersCutThroughIndex + 5;
        int v = s->cornersCutThroughIndex;
        if (s->cornersCutThroughIndex >= s->smoothedThroughIndex)
        {
            v = s->smoothedThroughIndex;
        }
        s->cornersCutThroughIndex = v;
        s->cornerPassCount = 0;
    }
    return 3;
}

template __declspec(noinline) const unsigned &std::vector<unsigned>::operator[](size_type) const;

// FUNCTION: 0x00A4D1F0
int Pathfinding::Pathfinder::RunLeg(Path *state, Path *path)
{
    if (!state->hasValidSearch)
        return 5;
    const std::vector<unsigned> &route = state->abstractRoute;
    int count = static_cast<int>(route.size());
    if (state->abstractRouteIndex == count - 1)
    {
        state->routeSearchDone = true;
        return 3;
    }
    if (!areaGrid)
        return 5;
    Grid *grid = static_cast<AreaGridEntry *>(areaGrid)->grid;
    if (!grid)
        return 5;
    MapSearchEnvironment env(grid, this);
    int endCol = -1, endRow = -1;
    int last = static_cast<int>(route.size()) - 1;
    MapAbstraction *map = grid->abstraction;
    count = static_cast<int>(state->abstractRoute.size());
    int col, row;
    if (!count)
    {
        col = grid->ColumnOfPoint(&state->startPosition.x);
        row = grid->RowOfPoint(&state->startPosition.x);
        endCol = grid->ColumnOfPoint(&state->goalPosition.x);
        endRow = grid->RowOfPoint(&state->goalPosition.x);
    }
    else
    {
        if (state->abstractRouteIndex == 0)
        {
            col = grid->ColumnOfPoint(&state->startPosition.x);
            row = grid->RowOfPoint(&state->startPosition.x);
        }
        else
        {
            col = state->legStartCell >> 16;
            row = state->legStartCell & 0xffff;
        }
        // Every path into the loop advances the route index first. This test can never pass (count is non-zero
        // here), but it gives the loop a second entry, and VC8 then leaves the loop top unpadded and unrotated and
        // keeps the "jb found; jmp top" latch of the original. The duplicated increments merge into one.
        if (!count)
            goto advance;
        ++state->abstractRouteIndex;
    nextEntrance:
        if (state->abstractRouteIndex < last)
        {
            if (!map)
                goto advance;
            map->EntranceCell(route[state->abstractRouteIndex] >> 16, route[state->abstractRouteIndex] & 0xffff,
                              &endCol, &endRow);
            if (grid->CellKind(endRow, endCol) >= 8)
            {
            advance:
                ++state->abstractRouteIndex;
                goto nextEntrance;
            }
        }
        else
        {
            state->abstractRouteIndex = last;
            endCol = grid->ColumnOfPoint(&state->goalPosition.x);
            endRow = grid->RowOfPoint(&state->goalPosition.x);
        }
    }
    if (col == -1 || row == -1 || endCol == -1 || endRow == -1)
    {
        state->hasValidSearch = false;
        return 5;
    }
    if (state->incompleteLegCount > 0)
        env.ignoreCellPenalties = true;
    else if (path->wide)
        env.wide = true;

    std::vector<unsigned> cells;
    bool success =
        fineSearch.Search(&env, (col << 16) | row, (endCol << 16) | endRow, &cells, timer, timeLimit, grid->columns);
    if (cells.size() == 0)
    {
        state->hasValidSearch = false;
        return 5;
    }
    const std::vector<unsigned> &cellPath = cells;
    unsigned cut = 0;
    if (state->abstractRouteIndex + 1 < static_cast<int>(route.size()) && !path->farGoal && success)
    {
        int nextColumn;
        int nextRow;
        map->EntranceCell(route[state->abstractRouteIndex + 1] >> 16, route[state->abstractRouteIndex + 1] & 0xffff,
                          &nextColumn, &nextRow);
        if (!static_cast<char>(IsGentleTurn(cells.back() >> 16, cells.back() & 0xffff, cellPath[0] >> 16,
                                            cellPath[0] & 0xffff, nextColumn, nextRow)) &&
            state->abstractRouteIndex < count - 1)
        {
            MapAbstraction *blockMap = grid->abstraction;
            int block = blockMap->BlockOfCell(cellPath[0] >> 16, cellPath[0] & 0xffff);
            for (unsigned i = 1; i < cells.size(); ++i)
            {
                if (blockMap->BlockOfCell(cellPath[i] >> 16, cellPath[i] & 0xffff) != block)
                    break;
                cut = i;
            }
            cut >>= 1;
            if (IsObtuseTurn(cells.back() >> 16, cells.back() & 0xffff, cellPath[0] >> 16, cellPath[0] & 0xffff,
                             nextColumn, nextRow))
                cut >>= 1;
        }
    }
    path->waypointExtra->fineExpansions += fineSearch.expansions;
    int firstCol = cellPath[0] >> 16;
    int firstRow = static_cast<unsigned short>(cellPath[0]);
    if (grid->CellKind(firstRow, firstCol) == 7)
    {
        state->hasValidSearch = false;
        Math::Vector4f positionBuffer;
        float *position = grid->CellPosition(&positionBuffer.x, firstRow, firstCol, false, 0);
        Math::Vector4f *barred = path->GetBarredPosition();
        barred->v = *reinterpret_cast<const __m128 *>(position);
        return 6;
    }
    state->legStartCell = cellPath[cut];
    if (!path->GetPointCount())
    {
        path->AddWaypoint(Waypoint(state->startPosition.x, state->startPosition.y, state->startPosition.z));
        AppendCellPath(state, path, cells, cut, true);
        Smooth(path, 0, path->GetPointCount() - 1);
        state->smoothedThroughIndex = path->GetPointCount() - 1;
        state->collapseEndIndex = path->GetPointCount() - 1;
        state->tailLength = 0.0f;
    }
    else
    {
        int first = path->GetPointCount() - 1;
        AppendCellPath(state, path, cells, cut, false);
        Smooth(path, first, path->GetPointCount() - 1);
    }
    if (!success && state->abstractRouteIndex != count - 1)
    {
        if (++state->incompleteLegCount > 1)
            state->routeSearchDone = true;
        return 3;
    }
    state->incompleteLegCount = 0;
    if (count && state->abstractRouteIndex != count - 1)
        return 3;
    if (success)
    {
        path->AddWaypoint(Waypoint(state->goalPosition.x, state->goalPosition.y, state->goalPosition.z));
    }
    state->routeSearchDone = true;
    return 3;
}

// FUNCTION: 0x00A4D8E0
int Pathfinding::Pathfinder::Setup(void *start, void *goal, Path *path)
{
    float *startPoint = static_cast<float *>(start);
    float *goalPoint = static_cast<float *>(goal);
    if (!areaGrid)
        return 5;
    Grid *grid = static_cast<AreaGridEntry *>(areaGrid)->grid;
    if (!grid)
        return 5;
    MapAbstraction *map = grid->abstraction;
    if (!map)
        return 5;
    MapAbstractionSearchEnvironment env(map, grid);
    env.wide = path->wide;
    int startColumn = grid->ColumnOfPoint(startPoint);
    int startRow = grid->RowOfPoint(startPoint);
    int startBlock = map->BlockOfCell(startColumn, startRow);
    int startRegion = map->RegionOfCell(startColumn, startRow);
    int goalColumn = grid->ColumnOfPoint(goalPoint);
    int goalRow = grid->RowOfPoint(goalPoint);
    int goalBlock = map->BlockOfCell(goalColumn, goalRow);
    int goalRegion = map->RegionOfCell(goalColumn, goalRow);
    if (startRegion == -1 || goalRegion == -1)
        return 8;
    int startSuperBlock = map->ParentBlock(startBlock);
    int startSuperEntrance = map->ParentEntrance(startBlock, startRegion);
    int goalSuperBlock = map->ParentBlock(goalBlock);
    int goalSuperEntrance = map->ParentEntrance(goalBlock, goalRegion);
    // built and destroyed unused, as the exe has it
    std::vector<unsigned int> unused;
    if (startBlock == goalBlock && startRegion == goalRegion)
    {
        path->abstractRouteIndex = 0;
        path->abstractRoute.resize(0, 0);
        path->hasValidSearch = true;
        path->startPosition = *static_cast<Math::Vector4f *>(start);
        path->goalPosition = *static_cast<Math::Vector4f *>(goal);
        return 7;
    }
    if (map->HasSecondLevel() && path->superRoute.size() == 0 && startSuperEntrance != 255 &&
        goalSuperEntrance != 255 && (startSuperBlock != goalSuperBlock || startSuperEntrance != goalSuperEntrance))
    {
        MapSuperAbstractionSearchEnvironment super(map, grid);
        map->OverrideSuperEntrancePlace(startSuperBlock, startSuperEntrance, startColumn, startRow);
        map->OverrideSuperEntrancePlace(goalSuperBlock, goalSuperEntrance, goalColumn, goalRow);
        abstractSearch.Search(&super, (startSuperBlock << 16) | startSuperEntrance,
                              (goalSuperBlock << 16) | goalSuperEntrance, &path->superRoute, timer, timeLimit);
        map->RestoreSuperEntrancePlaces();
        if (!path->superRoute.size())
            return 5;
        return 4;
    }
    if (path->superRoute.size() > 5)
        env.SetRouteMask(&path->superRoute);
    if (path->superRoute.size() > 25)
    {
        int mid = (int)path->superRoute.size() / 2;
        unsigned int *node = &path->superRoute[mid];
        unsigned int *superBlock = &path->superRoute[mid];
        map->FindChildEntrance(*superBlock >> 16, *node & 0xffff, &goalBlock, &goalRegion);
        if (goalBlock == -1 || goalRegion == -1)
            return 5;
    }
    else
    {
        map->OverrideEntrancePlace(startBlock, startRegion, startColumn, startRow);
        map->OverrideEntrancePlace(goalBlock, goalRegion, goalColumn, goalRow);
    }
    abstractSearch.Search(&env, (startBlock << 16) | startRegion, (goalBlock << 16) | goalRegion, &path->abstractRoute,
                          timer, timeLimit);
    map->RestoreEntrancePlaces();
    std::reverse(path->abstractRoute.begin(), path->abstractRoute.end());
    if (!path->abstractRoute.size())
    {
        path->hasValidSearch = false;
        return 5;
    }
    path->abstractRouteIndex = 0;
    path->hasValidSearch = true;
    path->startPosition = *static_cast<Math::Vector4f *>(start);
    path->goalPosition = *static_cast<Math::Vector4f *>(goal);
    return 4;
}

// FUNCTION: 0x00A4DDA0
int Pathfinding::Pathfinder::ReplanLongRoute(float *goalPoint, Path *pathSearch)
{
    Grid *grid;
    MapAbstraction *abstraction;
    if (areaGrid && (grid = static_cast<AreaGridEntry *>(areaGrid)->grid) && (abstraction = grid->abstraction))
    {
        MapAbstractionSearchEnvironment env(abstraction, grid);
        int col = grid->ColumnOfPoint(goalPoint);
        int row = grid->RowOfPoint(goalPoint);
        int block = abstraction->BlockOfCell(col, row);
        unsigned int region = abstraction->RegionOfCell(col, row);
        if (region == (unsigned int)-1)
            return 8;

        std::vector<unsigned int> &route = pathSearch->abstractRoute;
        route.pop_back();
        route.pop_back();
        std::vector<unsigned int> mask;
        int parent = abstraction->ParentBlock(route.back() >> 16);
        int entrance = abstraction->ParentEntrance(route.back() >> 16, route.back() & 0xffff);
        for (unsigned int i = 0; i < pathSearch->superRoute.size(); ++i)
        {
            mask.push_back(pathSearch->superRoute[i]);
            if (pathSearch->superRoute[i] == ((parent << 16) | (entrance & 0xffff)))
                break;
        }
        env.SetRouteMask(&mask);

        if (block != -1 && region != (unsigned int)-1)
        {
            std::vector<unsigned int> result;
            abstraction->OverrideEntrancePlace(block, region, col, row);
            abstractSearch.Search(&env, route.back(), (block << 16) | region, &result, timer, timeLimit);
            abstraction->RestoreEntrancePlaces();
            while (!result.empty())
            {
                if (result.back() != route.back())
                    route.push_back(result.back());
                result.pop_back();
            }
            return 4;
        }
    }
    return 5;
}

// FUNCTION: 0x00A4E120
Pathfinding::Pathfinder::~Pathfinder()
{
}

// FUNCTION: 0x00A4E1B0
int Pathfinding::Pathfinder::Step(void *startPosition, void *goalPosition, Path **holder)
{
    float *start = static_cast<float *>(startPosition);
    float *goal = static_cast<float *>(goalPosition);
    Path *search = *holder;
    int flag;
    volatile int &smoothingAllowed = flag;
    smoothingAllowed = ((*holder)->farGoal == 0);
    ++search->stepCount;

    int nextIndex = (*holder)->nextIndex;
    if (search->smoothingStartIndex > nextIndex)
        nextIndex = search->smoothingStartIndex;
    search->smoothingStartIndex = nextIndex;

    if (IsSmoothingDone(search, holder))
        return 1;

    if (!search->hasValidSearch)
    {
        if (CanWalkStraight(start, goal, 0, 0))
        {
            (*holder)->ClearWaypoints();
            Waypoint point;
            point.x = start[0];
            point.y = start[1];
            point.z = start[2];
            (*holder)->AddWaypoint(point);
            point.x = goal[0];
            point.y = goal[1];
            point.z = goal[2];
            (*holder)->AddWaypoint(point);
            return 1;
        }
        if (!search->hasValidSearch)
        {
            search->smoothingStartIndex = 0;
            int result = Setup(start, goal, *holder);
            if (result != 7)
                return result;
        }
    }

    int count = search->stepCount;
    if (count == 10 && search->superRoute.size() > 25)
        return ReplanLongRoute(goal, search);

    if (!NeedsSmoothing(search, holder))
        return RunLeg(search, *static_cast<Path *volatile *>(holder));
    if (!static_cast<unsigned char>(CanCornerPass(search, holder)) && (const int &)smoothingAllowed != 0)
        return SmoothWindow(search, holder);

    if (count % 2 != 0 || search->routeSearchDone)
    {
        _ReadWriteBarrier();
        if ((const unsigned int &)smoothingAllowed != 0u)
        {
            if (!static_cast<unsigned char>(ShouldCollapseTail(search, holder)))
                return CornerPass(search, holder);
            if (TailCollapsible(search, holder))
                return CollapseTail(search, holder);
        }
    }

    if (!search->routeSearchDone)
        return RunLeg(search, *holder);
    return 3;
}

// FUNCTION: 0x00A4E3A0
Pathfinding::Pathfinder::Pathfinder()
{
    smoothingSize = s_pathSmoothingSize;
    unkBC = 0;
    flag0C0 = 0;
    timeLimit = 0.0f;
    timer = 0;
    areaGrid = 0;
}

const float Pathfinding::Pathfinder::s_pathSmoothingSize = 2.0f;
