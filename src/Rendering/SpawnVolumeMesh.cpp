#include "PCH/GraphicsPCH.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/SpawnVolume.h"
#include <vector>
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/TriangleIndices16.h"

extern unsigned g_randomState;

// FUNCTION: 0x00ACE770 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::TriangleIndices16>::s_default''
template <>
GraphicsStructures::TriangleIndices16 ECBase::ECDynArray<GraphicsStructures::TriangleIndices16>::s_default =
    GraphicsStructures::TriangleIndices16();

static __forceinline Vector3f Scale(const Math::Vector4f *v, const float &s)
{
    Vector3f r;
    r.x = s * v->x;
    r.y = v->y * s;
    r.z = s * v->z;
    return r;
}

static __forceinline unsigned Rand15(unsigned &s)
{
    s = s * 0x343fd + 0x269ec3;
    return (s >> 16) & 0x7fff;
}

// FUNCTION: 0x0053F440
void GraphicsStructures::SpawnVolumeMesh::Sample(Vector3 *position, Vector3 *normal, bool within, bool invertNormals,
                                                 bool normalsAsDirection)
{
    Vector3f *outPosition = (Vector3f *)position;
    Vector3f *outNormal = (Vector3f *)normal;
    if (!(within && verts.size > 0))
    {
        if (tris.RawFirst() == 0 || tris.RawLast() - tris.RawFirst() == 0)
        {
            *outPosition = Vector3f();
            *outNormal = Vector3f::UnitZ();
            return;
        }
        float w1 = 0.0f, w2 = 0.0f, w3 = 0.0f;
        Vector3f sc, sb, sa;
        unsigned count = tris.size();
        unsigned idx = Rand15(g_randomState) % count;
        unsigned ia = tris.GetOrDefault(idx)->i0;
        unsigned ib = tris.GetOrDefault(idx)->i1;
        unsigned ic = tris.GetOrDefault(idx)->i2;
        Math::Vector4f *a = &verts[ia];
        Math::Vector4f *b = &verts[ib];
        Math::Vector4f *c = &verts[ic];
        unsigned st = g_randomState;
        w1 = (float)(int)Rand15(st) * 3.0518509447574615e-05;
        unsigned r2 = Rand15(st);
        w2 = (float)(int)r2 * 3.0518509447574615e-05;
        st = st * 0x343fd + 0x269ec3;
        g_randomState = st;
        w3 = (float)(int)((st >> 16) & 0x7fff) * 3.0518509447574615e-05;
        float inv = 1.0f / (w1 + w2 + w3);
        w1 = inv * w1;
        w2 = inv * w2;
        w3 = w3 * inv;
        sc = Scale(c, w3);
        sb = Scale(b, w2);
        sa = Scale(a, w1);
        *outPosition = sb + sa + sc;
        if (normalsAsDirection)
        {
            Math::Vector4f *na = &normals[ia];
            Math::Vector4f *nb = &normals[ib];
            Math::Vector4f *nc = &normals[ic];
            sc = Scale(nc, w3);
            sb = Scale(nb, w2);
            sa = Scale(na, w1);
            *outNormal = sb + sa + sc;
            if (invertNormals)
                *outNormal = -*outNormal;
        }
        else
            *outNormal = Vector3f::UnitZ();
    }
    else
    {
        unsigned cnt = verts.size;
        unsigned st = g_randomState;
        float k = 0.0f;
        Math::Vector4f *a, *b = 0;
        Vector3f sb, sa;
        a = &verts[Rand15(st) % (cnt - 1)];
        b = &verts[Rand15(st) % (cnt - 1)];
        st = st * 0x343fd + 0x269ec3;
        g_randomState = st;
        k = (float)(int)((st >> 16) & 0x7fff) * 3.0518509447574615e-05;
        float ik = 1.0f - k;
        sb = Scale(b, ik);
        sa = Scale(a, k);
        *outPosition = sb + sa;
        if (normalsAsDirection)
        {
            Math::Vector4f d(_mm_sub_ps(b->v, a->v));
            Math::Vector4f t;
            *outNormal = Vector3f(Vector3::Normalized(&t, &d)->v);
            if (invertNormals)
                *outNormal = -*outNormal;
        }
        else
            *outNormal = Vector3f::UnitZ();
    }
}

// From
// src/Rendering/0x00560490_GraphicsStructures_SpawnVolumeMesh_GetTriangle.cpp
// FUNCTION: 0x00560490
GraphicsStructures::TriangleIndices16 *GraphicsStructures::SpawnVolumeMesh::GetTriangle(unsigned int index)
{
    return tris.GetOrDefault(index);
}

// From
// src/Rendering/0x0058E3A0_GraphicsStructures_SpawnVolumeMesh_SpawnVolumeMesh.cpp
// FUNCTION: 0x0058E3A0
GraphicsStructures::SpawnVolumeMesh::SpawnVolumeMesh() : verts(0), normals(0), tris(0)
{
}
