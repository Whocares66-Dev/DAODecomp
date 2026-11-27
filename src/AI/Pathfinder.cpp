#include "Math/Vector4f.h"

#include <math.h>
#include "Pathfinding/Pathfinder.h"

namespace Pathfinding {
int __stdcall IsFartherThan2D(float* a, float* b, float r);
}


namespace Pathfinding {
float __stdcall OctileDistance2D(float* a, float* b);
}


;

namespace Pathfinding {
struct PathSearch {
    int pad0[12];
    int unk30;
    int pad1[2];
    int unk3C;
    int pad2[1];
    int unk44;
};
}


namespace Pathfinding {
struct PathSearchData {
    char pad0[0x70];
    int range[3];
};
}


namespace Pathfinding {
struct PathSearchState {
    int pad0[12];
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
};
}


static __forceinline int RangeCount(Pathfinding::PathSearchData* d)
{
    int* r = d->range;
    int first = r[1];
    if (first == 0) {
        return 0;
    }
    return (r[2] - first) / 12;
}

int Pathfinding::Pathfinder::IsFartherThan2D(float* a, float* b, float r)
{
    float dx = fabsf(a[0] - b[0]);
    float dy = fabsf(a[1] - b[1]);
    if (dx * dx + dy * dy > r * r)
        return 1;
    return 0;
}

struct __declspec(align(16)) AlignedVec3 {
    float x, y, z, w;
    __forceinline AlignedVec3(const Vector3& src) {
        reinterpret_cast<Vector3*>(this)->CopyXYZ(const_cast<Vector3*>(&src));
    }
    __forceinline const float* Ptr() const { return &x; }
};

// FUNCTION: 0x00A4BA70
int Pathfinding::Pathfinder::ShouldCollapseTail(void* pathSearch, void* pathSearchHolder) {
    Pathfinding::PathSearch* s = (Pathfinding::PathSearch*)pathSearch;
    int d = s->unk3C - s->unk44;
    if (d > 5 || s->unk3C == s->unk30) {
        return true;
    }
    return false;
}

// FUNCTION: 0x00A4BF00
float Pathfinding::Pathfinder::Distance2D(float* a, float* b)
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
    double s = dy; s *= s; s += (double)dx * dx;
    return (float)sqrt((float)s);
}

// FUNCTION: 0x00A4C020
int __stdcall Pathfinding::IsFartherThan2D(float* a, float* b, float r)
{
    float dx = fabsf(a[0] - b[0]);
    float dy = fabsf(a[1] - b[1]);
    if (dx * dx + dy * dy > r * r)
        return 1;
    return 0;
}

// FUNCTION: 0x00A4C090
float __stdcall Pathfinding::OctileDistance2D(float* a, float* b)
{
    static unsigned s_guard;
    static float s_sqrt2;
    if ((s_guard & 1) == 0) {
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

// FUNCTION: 0x00A4C2A0
int Pathfinding::Pathfinder::Collapse(Path* path, int first, int last)
{
    Pathfinding::Path* p = path;
    int n = last - first;
    if (n < 2) {
        return 0;
    }
    __declspec(align(16)) Vector3 local_30;
    __declspec(align(16)) Vector3 local_20;
    local_30.CopyXYZ(p->GetWaypoint(last));
    local_20.CopyXYZ(p->GetWaypoint(first));
    bool canWalk = this->CanWalkStraight(&local_20.x, &local_30.x, 0, 0);
    if (canWalk) {
        if (n - 1 > 0) {
            int k = n - 1;
            do {
                p->RemoveWaypoint(first + 1);
                k = k - 1;
            } while (k != 0);
        }
        float twice = this->smoothingSize + this->smoothingSize;
        if (IsFartherThan2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(first + 1), twice) != 0) {
            int cnt = (int)(Distance2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(first + 1)) / this->smoothingSize);
            float* w1 = (float*)p->GetWaypoint(first + 1);
            float* w0 = (float*)p->GetWaypoint(first);
            if (cnt > 0) {
                float denom = (float)(cnt + 1);
                int i = 1;
                int c = cnt;
                do {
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
    } else {
        int mid = last - n / 2;
        int r1 = this->Collapse(path, first, mid);
        int r2 = this->Collapse(path, mid - r1, last - r1);
        return r2 + r1;
    }
}

// FUNCTION: 0x00A4C5E0
int Pathfinding::Pathfinder::CollapseTail(void* pathSearch, void* pathSearchHolder)
{
    int* ps = (int*)pathSearch;
    int r = Collapse((Pathfinding::Path *)(*(void**)pathSearchHolder), ps[0x30 / 4], ps[0x34 / 4]);
    ps[0x34 / 4] = ps[0x34 / 4] - r;
    int v = ps[0x34 / 4];
    ps[0x30 / 4] = v;
    ps[0x3c / 4] = (ps[0x3c / 4] < v) ? ps[0x3c / 4] : v;
    return 3;
}

// FUNCTION: 0x00A4C930
void Pathfinding::Pathfinder::CutCorner(Path* path, int i0, int i1, int i2, float size, int* outAdded, int* outChanged)
{
    int count = (int)path->waypoints.InlineSize();
    if (i0 < 0 || i1 < 0 || i2 < 0 || i0 >= count || i1 >= count || i2 >= count) {
        return;
    }
    *outChanged = 0;
    int skipA = 0;
    int skipC = 0;
    *outAdded = 0;

    Vector3 na, nc, c, a, b;
    float* p = (float*)path->GetWaypoint(i0);
    a.x = p[0]; a.y = p[1]; a.z = p[2];
    p = (float*)path->GetWaypoint(i1);
    b.x = p[0]; b.y = p[1]; b.z = p[2];
    p = (float*)path->GetWaypoint(i2);
    c.x = p[0]; c.y = p[1]; c.z = p[2];

    if (!IsFartherThan2D(&a.x, &b.x, 0.0f)) {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }
    if (!IsFartherThan2D(&c.x, &b.x, 0.0f)) {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }
    if (!IsFartherThan2D(&a.x, &c.x, 0.5f)) {
        path->RemoveWaypoint(i1);
        *outChanged = 1;
        return;
    }

    if (fabsf((b.y - a.y) * (c.x - b.x) - (c.y - b.y) * (b.x - a.x)) < 0.01) {
        if (!IsFartherThan2D(&a.x, &c.x, smoothingSize)) {
            path->RemoveWaypoint(i1);
            *outChanged = 1;
        }
        return;
    }

    float twoSize = size + size;
    if (IsFartherThan2D(&a.x, &b.x, twoSize)) {
        na.x = a.x - (a.x - b.x) * 0.5;
        na.y = a.y - (a.y - b.y) * 0.5;
        na.z = a.z - (a.z - b.z) * 0.5;
        a.x = na.x;
        a.y = na.y;
        a.z = na.z;
    } else {
        skipA = 1;
    }

    if (IsFartherThan2D(&c.x, &b.x, twoSize)) {
        nc.x = c.x - (c.x - b.x) * 0.5;
        nc.y = c.y - (c.y - b.y) * 0.5;
        nc.z = c.z - (c.z - b.z) * 0.5;
        c.x = nc.x;
        c.y = nc.y;
        c.z = nc.z;
    } else {
        skipC = 1;
    }

    if (!CanWalkStraight(AlignedVec3(a).Ptr(), AlignedVec3(c).Ptr(), 0, 0)) {
        if (!IsObtuseTurn(&a.x, &b.x, &c.x)) {
            Vector3 p1 = b;
            float d = Distance2D(&a.x, &b.x);
            if (!(d < 0.55f)) {
                if (d != 0.0f) {
                    d = (float)((d - 0.5) / d);
                }
                p1.x = a.x + (b.x - a.x) * d;
                p1.y = a.y + (b.y - a.y) * d;
                d = Distance2D(&b.x, &c.x);
                if (!(d < 0.55f)) {
                    if (d != 0.0f) {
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
    } else {
        bool changed = false;
        *outChanged = 1;
        if (!skipA) {
            path->SetWaypoint(&na.x, i1);
            *outAdded = *outAdded + 1;
            changed = true;
        }
        if (!skipC) {
            if (!changed) {
                path->SetWaypoint(&nc.x, i1);
                changed = true;
            } else {
                path->InsertWaypoint(&nc.x, *outAdded + i2 - 1);
            }
            *outAdded = *outAdded + 1;
        }
        if (!changed) {
            path->RemoveWaypoint(i1);
        }
    }
}

// FUNCTION: 0x00A4D110
int Pathfinding::Pathfinder::CornerPass(void* pathSearch, void* pathSearchHolder)
{
    Pathfinding::PathSearchState* s = (Pathfinding::PathSearchState*)pathSearch;
    Pathfinding::PathSearchData** holder = (Pathfinding::PathSearchData**)pathSearchHolder;
    int before = RangeCount(*holder);
    int more = CutCornersInWindow(pathSearch, (Pathfinding::Path *)(*holder), 1.5f, (unsigned char*)&more);
    s->unk40 = s->unk40 + 1;
    s->unk30 = s->unk30 + (RangeCount(*holder) - before);
    s->unk34 = s->unk34 + (RangeCount(*holder) - before);
    if (more == 0 || 10 < s->unk40) {
        s->unk3C = s->unk3C + 5;
        int v = s->unk3C;
        if (s->unk3C >= s->unk30) {
            v = s->unk30;
        }
        s->unk3C = v;
        s->unk40 = 0;
    }
    return 3;
}
