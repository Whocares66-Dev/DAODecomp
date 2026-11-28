#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E110_NXU_EnumToString.cpp
// FUNCTION: 0x0089E110 NXU::EnumToString
const char *NXU::EnumToString(NxWheelShapeFlags value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_WF_WHEEL_AXIS_CONTACT_NORMAL";
    case 2:
        return "NX_WF_INPUT_LAT_SLIPVELOCITY";
    case 4:
        return "NX_WF_INPUT_LNG_SLIPVELOCITY";
    case 8:
        return "NX_WF_UNSCALED_SPRING_BEHAVIOR";
    case 0x10:
        return "NX_WF_AXLE_SPEED_OVERRIDE";
    case 0x20:
        return "NX_WF_EMULATE_LEGACY_WHEEL";
    case 0x40:
        result = "NX_WF_CLAMPED_FRICTION";
    }
    return result;
}

#define NDEBUG
// NxuStream2 NXU_hull.cpp (PhysX SDK 2.8.1 tools): the part of the unit
// ComputeHull needs. overhullv and overhull are static there, so VC8 gives them
// register conventions (overhullv: verts in edi, verts_count in ecx), which is
// why their bodies are here.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <float.h>

#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_hull.h"

#undef NX_ALLOC
#undef NX_FREE
#define NX_ALLOC(x, y) malloc(x)
#define NX_FREE(x) free(x)

#ifdef HULL_NAMESPACE
namespace HULL_NAMESPACE
{
#endif

template <class Type> class Array
{
  public:
    Array(int s = 0);
    ~Array();
    void allocate(int s);
    void SetSize(int s);
    Type &Add(Type);
    Type *element;
    int count;
    int array_size;
    const Type &operator[](int i) const
    {
        assert(i >= 0 && i < count);
        return element[i];
    }
    Type &operator[](int i)
    {
        assert(i >= 0 && i < count);
        return element[i];
    }
};

template <class Type> Array<Type>::Array(int s)
{
    count = 0;
    array_size = 0;
    element = NULL;
    if (s)
    {
        allocate(s);
    }
}

template <class Type> Array<Type>::~Array()
{
    if (element != NULL)
    {
        NX_FREE(element);
    }
    count = 0;
    array_size = 0;
    element = NULL;
}

template <class Type> void Array<Type>::allocate(int s)
{
    Type *old = element;
    array_size = s;
    element = (Type *)NX_ALLOC(sizeof(Type) * array_size, CONVEX_TEMP);
    for (int i = 0; i < count; i++)
    {
        element[i] = old[i];
    }
    if (old)
    {
        NX_FREE(old);
    }
}

template <class Type> void Array<Type>::SetSize(int s)
{
    if (s == 0)
    {
        if (element)
        {
            NX_FREE(element);
            element = NULL;
        }
        array_size = s;
    }
    else
    {
        allocate(s);
    }
    count = s;
}

template <class Type> Type &Array<Type>::Add(Type t)
{
    if (count == array_size)
    {
        allocate((array_size) ? array_size * 2 : 16);
    }
    element[count++] = t;
    return element[count - 1];
}

class int3
{
  public:
    int x, y, z;
    int3() {};
    int3(int _x, int _y, int _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};

template <class T> T Min(const T &a, const T &b)
{
    return (a < b) ? a : b;
}

#define PI (3.1415926535897932384626433832795f)
#define DEG2RAD (PI / 180.0f)

class float3 // 3D
{
  public:
    float x, y, z;
    float3()
    {
        x = 0;
        y = 0;
        z = 0;
    };
    float3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    };
    float &operator[](int i)
    {
        return ((float *)this)[i];
    }
    const float &operator[](int i) const
    {
        return ((float *)this)[i];
    }
};

float3 &operator+=(float3 &a, const float3 &b);
float3 &operator-=(float3 &a, const float3 &b);
float magnitude(const float3 &v);
float3 operator-(const float3 &a, const float3 &b);
float3 operator*(const float3 &v, const float s);
float dot(const float3 &a, const float3 &b);
float3 VectorMax(const float3 &a, const float3 &b);
float3 VectorMin(const float3 &a, const float3 &b);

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

#define REAL3 float3
#define REAL float
#define PAPERWIDTH (0.001f)

extern float planetestepsilon;

class ConvexH
{
  public:
    class HalfEdge
    {
      public:
        short ea;
        unsigned char v;
        unsigned char p;
        HalfEdge()
        {
        }
        HalfEdge(short _ea, unsigned char _v, unsigned char _p) : ea(_ea), v(_v), p(_p)
        {
        }
    };
    Array<REAL3> vertices;
    Array<HalfEdge> edges;
    Array<Plane> facets;
    ConvexH(int vertices_size, int edges_size, int facets_size);
};

int AssertIntact(ConvexH &convex);
ConvexH *ConvexHMakeCube(const REAL3 &bmin, const REAL3 &bmax);
ConvexH *ConvexHCrop(ConvexH &convex, const Plane &slice);
extern float minadjangle;
int candidateplane(Plane *planes, int planes_count, ConvexH *convex, float epsilon);

class PHullResult
{
  public:
    unsigned int mVcount;
    unsigned int mIndexCount;
    unsigned int mFaceCount;
    float *mVertices;
    unsigned int *mIndices;
};

class Tri;

static Array<Tri *> tris;

int calchull(float3 *verts, int verts_count, int *&tris_out, int &tris_count, int vlimit);
int calchullpbev(float3 *verts, int verts_count, int vlimit, Array<Plane> &planes, float bevangle);

static int overhull(Plane *planes, int planes_count, float3 *verts, int verts_count, int maxplanes, float3 *&verts_out,
                    int &verts_count_out, int *&faces_out, int &faces_count_out, float inflate)
{
    int i, j;
    if (verts_count < 4)
        return 0;
    maxplanes = Min(maxplanes, planes_count);
    float3 bmin(verts[0]), bmax(verts[0]);
    for (i = 0; i < verts_count; i++)
    {
        bmin = VectorMin(bmin, verts[i]);
        bmax = VectorMax(bmax, verts[i]);
    }
    float diameter = magnitude(bmax - bmin);
    bmin -= float3(inflate * 2.5f, inflate * 2.5f, inflate * 2.5f);
    bmax += float3(inflate * 2.5f, inflate * 2.5f, inflate * 2.5f);
    for (i = 0; i < planes_count; i++)
    {
        planes[i].dist -= inflate;
    }
    float3 emin = bmin;
    float3 emax = bmax;
    float epsilon = 0.01f;
    planetestepsilon = magnitude(emax - emin) * PAPERWIDTH;
    float maxdot_minang = cosf(DEG2RAD * minadjangle);
    for (j = 0; j < 6; j++)
    {
        float3 n(0, 0, 0);
        n[j / 2] = (j % 2) ? 1.0f : -1.0f;
        for (i = 0; i < planes_count; i++)
        {
            if (dot(n, planes[i].normal) > maxdot_minang)
            {
                (*((j % 2) ? &bmax : &bmin)) += n * (diameter * 0.5f);
                break;
            }
        }
    }
    ConvexH *c = ConvexHMakeCube(REAL3(bmin), REAL3(bmax));
    int k;
    while (maxplanes-- && (k = candidateplane(planes, planes_count, c, epsilon)) >= 0)
    {
        ConvexH *tmp = c;
        c = ConvexHCrop(*tmp, planes[k]);
        if (c == NULL)
        {
            c = tmp;
            break;
        }
        if (!AssertIntact(*c))
        {
            c = tmp;
            break;
        }
        delete tmp;
    }

    faces_out = (int *)NX_ALLOC(sizeof(int) * (1 + c->facets.count + c->edges.count), CONVEX_TEMP);
    faces_count_out = 0;
    i = 0;
    faces_out[faces_count_out++] = -1;
    k = 0;
    while (i < c->edges.count)
    {
        j = 1;
        while (j + i < c->edges.count && c->edges[i].p == c->edges[i + j].p)
        {
            j++;
        }
        faces_out[faces_count_out++] = j;
        while (j--)
        {
            faces_out[faces_count_out++] = c->edges[i].v;
            i++;
        }
        k++;
    }
    faces_out[0] = k;
    verts_out = c->vertices.element;
    verts_count_out = c->vertices.count;
    for (i = 0; i < c->vertices.count; i++)
    {
        verts_out[i] = float3(c->vertices[i]);
    }
    c->vertices.count = c->vertices.array_size = 0;
    c->vertices.element = NULL;
    delete c;
    return 1;
}

static int overhullv(float3 *verts, int verts_count, int maxplanes, float3 *&verts_out, int &verts_count_out,
                     int *&faces_out, int &faces_count_out, float inflate, float bevangle, int vlimit)
{
    if (!verts_count)
        return 0;
    Array<Plane> planes;
    int rc = calchullpbev(verts, verts_count, vlimit, planes, bevangle);
    if (!rc)
        return 0;
    return overhull(planes.element, planes.count, verts, verts_count, maxplanes, verts_out, verts_count_out, faces_out,
                    faces_count_out, inflate);
}

// From src/ThirdParty_PhysX/0x008DDA60_NXU_ComputeHull.cpp
// FUNCTION: 0x008DDA60
bool ComputeHull(unsigned int vcount, const float *vertices, PHullResult &result, unsigned int vlimit, float inflate)
{

    int index_count;
    int *faces;
    float3 *verts_out;
    int verts_count_out;

    if (inflate == 0.0f)
    {
        int *tris_out;
        int tris_count;
        int ret = calchull((float3 *)vertices, (int)vcount, tris_out, tris_count, vlimit);
        if (!ret)
            return false;
        result.mIndexCount = (unsigned int)(tris_count * 3);
        result.mFaceCount = (unsigned int)tris_count;
        result.mVertices = (float *)vertices;
        result.mVcount = (unsigned int)vcount;
        result.mIndices = (unsigned int *)tris_out;
        return true;
    }

    int ret = overhullv((float3 *)vertices, vcount, 35, verts_out, verts_count_out, faces, index_count, inflate, 120.0f,
                        vlimit);
    if (!ret)
    {
        tris.SetSize(0);
        return false;
    }

    Array<int3> tris;
    int n = faces[0];
    int k = 1;
    for (int i = 0; i < n; i++)
    {
        int pn = faces[k++];
        for (int j = 2; j < pn; j++)
            tris.Add(int3(faces[k], faces[k + j - 1], faces[k + j]));
        k += pn;
    }
    NX_FREE(faces);

    result.mIndexCount = (unsigned int)(tris.count * 3);
    result.mFaceCount = (unsigned int)tris.count;
    result.mVertices = (float *)verts_out;
    result.mVcount = (unsigned int)verts_count_out;
    result.mIndices = (unsigned int *)tris.element;
    tris.element = NULL;
    tris.count = tris.array_size = 0;
#ifdef HULL_NAMESPACE
    HULL_NAMESPACE::tris.SetSize(0);
#else
    ::tris.SetSize(0);
#endif

    return true;
}

#ifdef HULL_NAMESPACE
}
#endif

// TinyXML 2.4.3 TiXmlBase::StringEqual (NXU copy): does p start with tag?
#include "NXU/TiXmlBase.h"

int __cdecl tolower(int c);

static inline int ToLower(int v, int encoding)
{
    if (encoding == 1)
    {
        if (v < 128)
            return tolower(v);
        return v;
    }
    else
    {
        return tolower(v);
    }
}

// From src/ThirdParty_PhysX/0x008DE630_NXU_TiXmlBase_StringEqual.cpp
// FUNCTION: 0x008DE630
bool NXU::TiXmlBase::StringEqual(const char *p, const char *tag, bool ignoreCase, int encoding)
{
    if (!p || !*p)
    {
        return false;
    }

    const char *q = p;

    if (ignoreCase)
    {
        while (*q && *tag && ToLower(*q, encoding) == ToLower(*tag, encoding))
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    else
    {
        while (*q && *tag && *q == *tag)
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    return false;
}
