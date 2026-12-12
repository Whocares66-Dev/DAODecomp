#pragma once
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/SpawnVolume.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/TriangleIndices16.h"
#include "Math/Vector4f.h"

namespace GraphicsStructures
{
// RTTI: derives from SpawnVolume. Members from the constructor 0x0058E3A0
// (two Array<Vector3f>, then the triangle array) and GetTriangle 0x00560490
// (ECDynArray::GetOrDefault inlined; 0x00C1EF64 is its s_default).
class SpawnVolumeMesh : public SpawnVolume
{
  public:
    SpawnVolumeMesh();
    virtual ~SpawnVolumeMesh() throw()
    {
    }
    virtual bool vf04(); // slot 1, 0x004137C0 (ReturnTrue)
    virtual void Sample(Math::Vector4f *outPosition, Math::Vector4f *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection);
    TriangleIndices16 *GetTriangle(unsigned int index);

    Array<Vector3f> verts;                      // +0x04
    Array<Vector3f> normals;                    // +0x10
    ECBase::ECDynArray<TriangleIndices16> tris; // +0x1C (first +0x20, last +0x24)
};
} // namespace GraphicsStructures
