#include <stdlib.h>
// Clears and releases the owned allocation and resets its two adjacent fields.
// From src/ThirdParty_PhysX/0x008A84F0_FUN_008A84F0.cpp
// FUNCTION: 0x008A84F0
void __fastcall FUN_008A84F0(void **param_1, int)
{
    if (*param_1 != 0)
    {
        free(*param_1);
    }
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
}

#include <new>
namespace NXU
{
void releaseCollectionMemory(void *p);
}
// Frees collection memory: forwards to operator delete.
// From src/ThirdParty_PhysX/0x008B5AA0_NXU_releaseCollectionMemory.cpp
// FUNCTION: 0x008B5AA0
void NXU::releaseCollectionMemory(void *p)
{
    ::operator delete(p);
}

namespace ECMemory
{
void __cdecl Free(void *p);
}

// From src/ThirdParty_PhysX/0x008B5AB0_FUN_008B5AB0.cpp
// FUNCTION: 0x008B5AB0
void __fastcall FUN_008B5AB0(int *param_1)
{
    if (param_1[1] != 0)
        ECMemory::Free((void *)param_1[1]);
    if (param_1[3] != 0)
        ECMemory::Free((void *)param_1[3]);
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
}

// Converts a nibble value (0..15) to its upper-case hex digit.
static char hex(char value);

// From src/ThirdParty_PhysX/0x008B6520_NXU_hex.cpp
// FUNCTION: 0x008B6520
static char hex(char value)
{
    if (value < 10)
    {
        value += '0';
        return value;
    }
    value += '7';
    return value;
}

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

// Depth-first search below root for an element called name (case-insensitive);
// with attr, the element's first attribute must also have that value. Its
// register convention (root in edi, attr in ebx) exists only because
// getElementText, its caller, is in the same unit.
// From src/ThirdParty_PhysX/0x008B66E0_NXU_getElement.cpp
// FUNCTION: 0x008B66E0
static TiXmlNode *getElement(TiXmlNode *root, const char *name, const char *attr)
{
    if (name == 0)
        return 0;
    TiXmlNode *found = 0;
    TiXmlNode *n = root->firstChild;
    while (n != 0)
    {
        if (n->type == 1 && _stricmp(n->Value(), name) == 0)
        {
            if (attr == 0)
            {
                found = n;
                break;
            }
            NXU::TiXmlAttribute *an = n->ToElement()->FirstAttribute();
            if (an != 0)
            {
                const char *s = an->value.data();
                if (_stricmp(s, attr) == 0)
                {
                    found = n;
                    break;
                }
            }
        }
        while (n->next == 0)
        {
            if (n == root)
                goto done;
            n = n->parent;
        }
        if (n == root)
            break;
        n = n->next;
    }
done:
    return found;
}

// Text of the first child (when it is text) of the element called name below
// root; found says whether the element exists. Its register convention (name in
// eax, root in edi) comes from its callers, the SchemaXML loads, in this unit.
// FUNCTION: 0x008B6780
static const char *getElementText(const char *name, bool &found, TiXmlNode *root)
{
    const char *ret = 0;
    TiXmlNode *e = getElement(root, name, 0);
    if (e)
    {
        found = true;
        TiXmlNode *c = e->firstChild;
        if (c && c->type == 4)
            ret = c->Value();
    }
    else
        found = false;
    return ret;
}

#include "NXU/SchemaStream.h" // verified class header (tools/adopt.py)
namespace NXU
{
// From src/ThirdParty_PhysX/0x008B71A0_FUN_008B71A0.cpp
// FUNCTION: 0x008B71A0
void SchemaStream::read(unsigned int *param_1)
{
    if (swapBytes)
    {
        readMem(reinterpret_cast<unsigned char *>(param_1) + 3, 1);
        readMem(reinterpret_cast<unsigned char *>(param_1) + 2, 1);
        readMem(reinterpret_cast<unsigned char *>(param_1) + 1, 1);
        readMem(param_1, 1);
    }
    else
    {
        readMem(param_1, 4);
    }
}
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

// FUNCTION: 0x008B6B90
void SchemaXML::load(NxQuat &q, const char *name, bool attribute)
{
    SchemaClass *sc = mSearch;
    if (sc)
    {
        const char *text = sc->locate(name);
        float v[4];
        if (text && Asc2Bin(text, 1, "ffff", v))
            q.setXYZW(v);
    }
}

// FUNCTION: 0x008B6DF0
void SchemaXML::load(NxPlane &p, const char *name, bool attribute)
{
    SchemaClass *sc = mSearch;
    if (sc)
    {
        const char *text = sc->locate(name);
        float v[4];
        if (text && Asc2Bin(text, 1, "fff f", v))
            p.set(v[0], v[1], v[2], v[3]);
    }
}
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
