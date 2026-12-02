#include <stdlib.h>

#include <new>
namespace NXU
{
void releaseCollectionMemory(void *p);
}

namespace ECMemory
{
void __cdecl Free(void *p);
}

// Converts a nibble value (0..15) to its upper-case hex digit.
static char hex(char value);

void NXU_hexByte(unsigned char b, char *out)
{
    out[0] = hex(b >> 4);
    out[1] = hex(b & 15);
}

#include <string.h>
#include "TiXml.h"

// NXU's own TinyXML copy has the layout of the engine's (see include/TiXml.h):
// node links at +0x10..+0x28, the tag in a TiXmlString at +0x20, the attribute
// set at +0x2C.

#include "NXU/SchemaStream.h" // verified class header (tools/adopt.py)
namespace NXU
{
int Asc2Bin(const char *source, int count, const char *spec, void *dest);

// One class read from the XML: its element at +0x8.
class SchemaClass
{
  public:
    int mLineNo;
    int mDepth;
    TiXmlNode *mNode;
    const char *locateAttribute(const char *name);
    // An attribute called name, or else the text of a child element so called.
    const char *locate(const char *name)
    {
        const char *ret = locateAttribute(name);
        if (!ret)
        {
            bool found;
            ret = getElementText(name, found, mNode);
        }
        return ret;
    }
};

} // namespace NXU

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
    float3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};
class Plane
{
  public:
    float3 normal;
    float dist;
    Plane(const float3 &n, float d) : normal(n), dist(d)
    {
    }
    Plane() : normal(), dist(0)
    {
    }
};
template <class Type> class Array
{
  public:
    Type *element;
    int count, array_size;
    Type &operator[](int i)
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
} // namespace NXU
using namespace NXU;
ConvexH *FUN_008DADE0();
// Constructs the eight corners and six facets of an axis-aligned box.
// From src/ThirdParty_PhysX/0x008DB310_FUN_008DB310.cpp
// FUNCTION: 0x008DB310
ConvexH *FUN_008DB310(const float3 &bmin, const float3 &bmax)
{
    ConvexH *convex = FUN_008DADE0();
    convex->vertices[0] = float3(bmin.x, bmin.y, bmin.z);
    convex->vertices[1] = float3(bmin.x, bmin.y, bmax.z);
    convex->vertices[2] = float3(bmin.x, bmax.y, bmin.z);
    convex->vertices[3] = float3(bmin.x, bmax.y, bmax.z);
    convex->vertices[4] = float3(bmax.x, bmin.y, bmin.z);
    convex->vertices[5] = float3(bmax.x, bmin.y, bmax.z);
    convex->vertices[6] = float3(bmax.x, bmax.y, bmin.z);
    convex->vertices[7] = float3(bmax.x, bmax.y, bmax.z);
    convex->facets[0] = Plane(float3(-1, 0, 0), bmin.x);
    convex->facets[1] = Plane(float3(1, 0, 0), -bmax.x);
    convex->facets[2] = Plane(float3(0, -1, 0), bmin.y);
    convex->facets[3] = Plane(float3(0, 1, 0), -bmax.y);
    convex->facets[4] = Plane(float3(0, 0, -1), bmin.z);
    convex->facets[5] = Plane(float3(0, 0, 1), -bmax.z);
    return convex;
}
