#include "Math/Vector3.h"
#define NDEBUG
#include <assert.h>
#define REAL3 float3
#define REAL float
#define COPLANAR 0
#define UNDER 1
#define OVER 2
/*----------------------------------------------------------------------
                Copyright (c) 2004 Open Dynamics Framework Group
                                        www.physicstools.org
                All rights reserved.

                Redistribution and use in source and binary forms, with or
without modification, are permitted provided that the following conditions are
met:

                Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

                Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

                Neither the name of the Open Dynamics Framework Group nor the
names of its contributors may be used to endorse or promote products derived
from this software without specific prior written permission.

                THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
CONTRIBUTORS 'AS IS' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE INTEL OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
-----------------------------------------------------------------------*/
#include <math.h>
Vector3 *Vector3::Cross(Vector3 *out, const Vector3 *a, const Vector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}
inline __declspec(noinline) void *Vector3::Scale3(void *out, const float *v, float s)
{
    float *o = (float *)out;
    o[0] = s * v[0];
    o[1] = v[1] * s;
    o[2] = s * v[2];
    return out;
}
inline __declspec(noinline) float Vector3::Dot3(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}
namespace NXU
{
class float3
{
  public:
    float x, y, z;
    float3()
    {
        x = 0;
        y = 0;
        z = 0;
    }
    float3(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
class Plane
{
  public:
    float3 normal;
    float dist;
};
template <class T> class Array
{
  public:
    T *element;
    int count, array_size;
    const T &operator[](int i) const
    {
        return element[i];
    }
    T &operator[](int i)
    {
        return element[i];
    }
};
class ConvexH
{
  public:
    class HalfEdge
    {
      public:
        short ea;
        unsigned char v, p;
    };
    Array<float3> vertices;
    Array<HalfEdge> edges;
    Array<Plane> facets;
};
int __cdecl PlaneTest(const Plane &, const float3 &);
float3 __cdecl TriNormal(const float3 &, const float3 &, const float3 &);
} // namespace NXU

namespace NXU
{
static float sqr(float a)
{
    return a * a;
}

float3 FUN_008D8AB0(const float3 &a, const float3 &b)
{
    return float3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static __forceinline float3 operator*(const float3 &v, float scale)
{
    float3 result;
    ::Vector3::Scale3(&result, &v.x, scale);
    return result;
}

static __forceinline float dot(const float3 &a, const float3 &b)
{
    return ::Vector3::Dot3(&a.x, &b.x);
}

static __forceinline float3 cross(const float3 &a, const float3 &b)
{
    float3 result;
    ::Vector3::Cross((::Vector3 *)&result, (const ::Vector3 *)&a, (const ::Vector3 *)&b);
    return result;
}

static float magnitude(const float3 &v)
{
    return sqrtf(sqr(v.x) + sqr(v.y) + sqr(v.z));
}

float3 TriNormal(const float3 &v0, const float3 &v1, const float3 &v2)
{
    // return the normal of the triangle
    // inscribed by v0, v1, and v2
    float3 cp = cross(FUN_008D8AB0(v1, v0), FUN_008D8AB0(v2, v1));
    float m = magnitude(cp);
    if (m == 0)
        return float3(1, 0, 0);
    return cp * (1.0f / m);
}

extern float planetestepsilon; // NXU_hull.cpp
int PlaneTest(const Plane &p, const REAL3 &v)
{
    REAL a = dot(v, p.normal) + p.dist;
    int flag = (a > planetestepsilon) ? OVER : ((a < -planetestepsilon) ? UNDER : COPLANAR);
    return flag;
}

// Validates the half-edge connectivity, face planes, and winding of a convex
// hull.
// FUNCTION: 0x008DA370
int FUN_008DA370(ConvexH &convex)
{
    int i;
    int estart = 0;
    for (i = 0; i < convex.edges.count; i++)
    {
        if (convex.edges[estart].p != convex.edges[i].p)
        {
            estart = i;
        }
        int inext = i + 1;
        if (inext >= convex.edges.count || convex.edges[inext].p != convex.edges[i].p)
        {
            inext = estart;
        }
        assert(convex.edges[inext].p == convex.edges[i].p);
        // HalfEdge &edge = convex.edges[i];
        int nb = convex.edges[i].ea;
        assert(nb != 255);
        if (nb == 255 || nb == -1)
            return 0;
        assert(nb != -1);
        assert(i == convex.edges[nb].ea);
    }
    for (i = 0; i < convex.edges.count; i++)
    {
        assert(COPLANAR == PlaneTest(convex.facets[convex.edges[i].p], convex.vertices[convex.edges[i].v]));
        if (COPLANAR != PlaneTest(convex.facets[convex.edges[i].p], convex.vertices[convex.edges[i].v]))
            return 0;
        if (convex.edges[estart].p != convex.edges[i].p)
        {
            estart = i;
        }
        int i1 = i + 1;
        if (i1 >= convex.edges.count || convex.edges[i1].p != convex.edges[i].p)
        {
            i1 = estart;
        }
        int i2 = i1 + 1;
        if (i2 >= convex.edges.count || convex.edges[i2].p != convex.edges[i].p)
        {
            i2 = estart;
        }
        if (i == i2)
            continue; // i sliced tangent to an edge and created 2 meaningless edges
        REAL3 localnormal = TriNormal(convex.vertices[convex.edges[i].v], convex.vertices[convex.edges[i1].v],
                                      convex.vertices[convex.edges[i2].v]);
        // assert(dot(localnormal,convex.facets[convex.edges[i].p].normal)>0);//Commented
        // out on Stan Melax' advice
        if (dot(localnormal, convex.facets[convex.edges[i].p].normal) <= 0)
            return 0;
    }
    return 1;
}

} // namespace NXU
