#include <math.h>

namespace NXU
{
class MemoryWriteBuffer
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual MemoryWriteBuffer *FUN_008D8770(unsigned int value);
    virtual void v11();
    virtual void write(const void *data, unsigned int size);
};
} // namespace NXU

// Stores a 32-bit value through the buffer's write slot.

namespace NXU
{

struct Raw8
{
    unsigned int lo;
    unsigned int hi;
};

class ImportMemoryReadBuffer
{
  public:
    int pad0;
    Raw8 *cursor; // +0x4
    double readDouble();
};

} // namespace NXU

extern float DAT_00C14F18;
extern float DAT_00C14F14;
namespace
{
class Vector3
{
  public:
    static float Dot3(const float *, const float *);
};
float Vector3::Dot3(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}
} // namespace
float FUN_008D9FD0(const float &a, const float &b)
{
    return a > b ? a : b;
}
float FUN_008DA000(const float &a, const float &b)
{
    return a < b ? a : b;
}
namespace NXU
{
template <class Type> class Array
{
  public:
    Type *element;
    int count;
    int array_size;
    const Type &operator[](int i) const
    {
        return element[i];
    }
    Type &operator[](int i)
    {
        return element[i];
    }
};
class float3
{
  public:
    float x, y, z;
};
inline int operator==(const float3 &a, const float3 &b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
class Plane
{
  public:
    float3 normal;
    float dist;
};
inline int operator==(const Plane &a, const Plane &b)
{
    return a.normal == b.normal && a.dist == b.dist;
}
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
__forceinline float dot(const float3 &a, const float3 &b)
{
    return Vector3::Dot3(&a.x, &b.x);
}
// Selects the hull plane with the greatest relative extent, rejecting
// near-parallel facets that cross it.

// From src/ThirdParty_PhysX/0x008D8770_FUN_008D8770.cpp
// FUNCTION: 0x008D8770
NXU::MemoryWriteBuffer *NXU::MemoryWriteBuffer::FUN_008D8770(unsigned int value)
{
    write(&value, 4);
    return this;
}

// From
// src/ThirdParty_PhysX/0x008D8890_NXU_ImportMemoryReadBuffer_readDouble.cpp
// FUNCTION: 0x008D8890
double NXU::ImportMemoryReadBuffer::readDouble()
{
    Raw8 *p = this->cursor;
    union {
        double d;
        Raw8 r;
    } v;
    v.r = *p;
    this->cursor = p + 1;
    return v.d;
}

// From src/ThirdParty_PhysX/0x008DA530_FUN_008DA530.cpp
// FUNCTION: 0x008DA530
int FUN_008DA530(Plane *planes, int planes_count, ConvexH *convex, float epsilon)
{
    int p = -1;
    float md = 0;
    int i, j;
    float maxdot_minang = cosf((float)(0.01745329238474369 * DAT_00C14F18));
    for (i = 0; i < planes_count; i++)
    {
        float d = 0;
        float dmax = 0;
        float dmin = 0;
        for (j = 0; j < convex->vertices.count; j++)
        {
            dmax = FUN_008D9FD0(dmax, dot(convex->vertices[j], planes[i].normal) + planes[i].dist);
            dmin = FUN_008DA000(dmin, dot(convex->vertices[j], planes[i].normal) + planes[i].dist);
        }
        float dr = dmax - dmin;
        if (dr < DAT_00C14F14)
            dr = 1.0f; // shouldn't happen.
        d = dmax / dr;
        if (d <= md)
            continue;
        for (j = 0; j < convex->facets.count; j++)
        {
            if (planes[i] == convex->facets[j])
            {
                d = 0;
                continue;
            }
            if (dot(planes[i].normal, convex->facets[j].normal) > maxdot_minang)
            {
                for (int k = 0; k < convex->edges.count; k++)
                {
                    if (convex->edges[k].p != j)
                        continue;
                    if (dot(convex->vertices[convex->edges[k].v], planes[i].normal) + planes[i].dist < 0)
                    {
                        d = 0; // so this plane wont get selected.
                        break;
                    }
                }
            }
        }
        if (d > md)
        {
            p = i;
            md = d;
        }
    }
    return (md > epsilon) ? p : -1;
}

} // namespace NXU
