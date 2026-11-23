// Candidate for 0x0058E3A0 GraphicsStructures::SpawnVolumeMesh::SpawnVolumeMesh.

#include "GraphicsStructures/SpawnVolume.h"

namespace Math { struct Vector4f { float x, y, z, w; }; }

namespace std {
template<class T>
struct vector {
    vector(unsigned int count);
    ~vector();
    int unk0, unk4, unk8;
};
}

namespace GraphicsStructures {

template<class T>
class Array {
public:
    Array(int growBy);
    ~Array();
private:
    int unk0, unk4, unk8;
};

struct TriangleIndices16 { unsigned short a, b, c; };

class SpawnVolumeMesh : public SpawnVolume {
public:
    SpawnVolumeMesh();
    virtual ~SpawnVolumeMesh();
    virtual void vf04();
    virtual void Sample(Vector3* outPosition, Vector3* outNormal, bool within, bool invertNormals, bool normalsAsDirection);
private:
    Array<Math::Vector4f> verts;
    Array<Math::Vector4f> normals;
    std::vector<TriangleIndices16> tris;
};

}

// FUNCTION: 0x0058E3A0
GraphicsStructures::SpawnVolumeMesh::SpawnVolumeMesh()
    : verts(0), normals(0), tris(0)
{
}
