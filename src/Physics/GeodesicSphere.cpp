// The original translation unit of the object 0x00A3C9E0..0x00A3D220 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// GeodesicSphere: the shared unit-sphere mesh (Physics::GetGeodesicSphere's
// s_sphere). Its vertex array at +0x0 has a 16-byte stride (16-aligned
// 3-vectors); +0x4 is the vertex count.

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"
#include "GeodesicSphere.h"
#include "Math/Vector3.h"
#include <algorithm>
#include <math.h>
#include <string.h>

// FUNCTION: 0x00A3C9E0
Vector3f *GeodesicSphere::GetRandomVertex()
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    return vertices + ((s_randomSeed >> 0x10) & 0x7fff) % count;
}

// FUNCTION: 0x00A3CA10
unsigned int GeodesicSphere::AddUniqueVertex(const Vector3f &point)
{
    const Vector3f n = Vector3::Normalized(point);

    for (unsigned int index = 0; index < count; ++index)
    {
        const Vector3f &vertex = vertices[index];
        if (fabsf(n.x - vertex.x) < Math::EPSILON && fabsf(n.y - vertex.y) < Math::EPSILON &&
            fabsf(n.z - vertex.z) < Math::EPSILON)
            return index;
    }
    vertices[count] = n;
    return count++;
}

// FUNCTION: 0x00A3CAF0
void GeodesicSphere::SubdivideTriangle(unsigned int i0, unsigned int i1, unsigned int i2,
                                       ECBase::ECDynArray<unsigned int> *outIndices)
{
    unsigned int midpoints[3];
    midpoints[0] = AddUniqueVertex(vertices[i0] * 0.5f + vertices[i1] * 0.5f);
    midpoints[1] = AddUniqueVertex(vertices[i0] * 0.5f + vertices[i2] * 0.5f);
    midpoints[2] = AddUniqueVertex(vertices[i1] * 0.5f + vertices[i2] * 0.5f);

    outIndices->push_back(i0);
    outIndices->push_back(midpoints[0]);
    outIndices->push_back(midpoints[1]);

    outIndices->push_back(midpoints[0]);
    outIndices->push_back(i1);
    outIndices->push_back(midpoints[2]);

    outIndices->push_back(midpoints[0]);
    outIndices->push_back(midpoints[2]);
    outIndices->push_back(midpoints[1]);

    outIndices->push_back(midpoints[1]);
    outIndices->push_back(midpoints[2]);
    outIndices->push_back(i2);
}

// FUNCTION: 0x00A3CCF0 ECBase::ECDynArray<unsigned int>::ECDynArray(const unsigned int *, unsigned int)

// FUNCTION: 0x00A3CD60
GeodesicSphere::GeodesicSphere(int levels)
{
    static float s_goldenRatio = (sqrtf(5.0f) + 1.0) * 0.5;

    static Vector3f s_icosahedronVertices[12] = {
        Vector3::Normalized(Vector3f(0, 1, s_goldenRatio)),  Vector3::Normalized(Vector3f(0, 1, -s_goldenRatio)),
        Vector3::Normalized(Vector3f(0, -1, s_goldenRatio)), Vector3::Normalized(Vector3f(0, -1, -s_goldenRatio)),
        Vector3::Normalized(Vector3f(1, s_goldenRatio, 0)),  Vector3::Normalized(Vector3f(1, -s_goldenRatio, 0)),
        Vector3::Normalized(Vector3f(-1, s_goldenRatio, 0)), Vector3::Normalized(Vector3f(-1, -s_goldenRatio, 0)),
        Vector3::Normalized(Vector3f(s_goldenRatio, 0, 1)),  Vector3::Normalized(Vector3f(s_goldenRatio, 0, -1)),
        Vector3::Normalized(Vector3f(-s_goldenRatio, 0, 1)), Vector3::Normalized(Vector3f(-s_goldenRatio, 0, -1))};
    static unsigned int s_icosahedronIndices[60] = {1, 4, 6, 0, 6,  4,  0,  2, 10, 0,  8, 2, 1, 3, 9, 1, 11, 3,  2, 5,
                                                    7, 3, 7, 5, 6,  10, 11, 7, 11, 10, 4, 9, 8, 5, 8, 9, 0,  10, 6, 0,
                                                    4, 8, 1, 6, 11, 1,  9,  4, 3,  11, 7, 3, 5, 9, 2, 7, 10, 2,  8, 5};
    const unsigned int subdivisionLevels = levels;
    const double exponent = static_cast<float>(subdivisionLevels);
    const float scale = pow(4.0, exponent);
    const unsigned int subdivisions = static_cast<unsigned int>(scale);
    vertices = new Vector3f[subdivisions * 10 + 2];
    memcpy(vertices, s_icosahedronVertices, sizeof(s_icosahedronVertices));
    count = _countof(s_icosahedronVertices);

    {
        ECBase::ECDynArray<unsigned int> indices(s_icosahedronIndices, _countof(s_icosahedronIndices));
        ECBase::ECDynArray<unsigned int> next(0);
        next.ReserveIfAboveSize(indices.size() * 4);
        ECBase::ECDynArray<unsigned int> *src = &indices;
        ECBase::ECDynArray<unsigned int> *dst = &next;
        for (unsigned level = 0; level < subdivisionLevels; ++level)
        {
            unsigned int n = src->size();
            for (unsigned i = 0; i < n; i += 3)
            {
                SubdivideTriangle((*src)[i], (*src)[i + 1], (*src)[i + 2], dst);
            }
            std::swap(src, dst);
            dst->Clear(false);
        }
    }
}

// Folded with GraphicsStructures::Array<Vector3>::~Array (0x0053E370).
GeodesicSphere::~GeodesicSphere()
{
    if (vertices != 0)
    {
        ::operator delete(vertices);
    }
}
