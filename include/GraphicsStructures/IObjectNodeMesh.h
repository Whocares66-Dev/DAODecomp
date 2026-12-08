#pragma once
#include "ECBase/ECDynArray.h"
namespace Math { class VectorUA4f; }
namespace ECBase { class ECString; }

namespace GraphicsStructures
{
class VertexElement;
class IObjectNodeMesh
{
  public:
    virtual ~IObjectNodeMesh()
    {
    }
    virtual void *LockVertexBuffer(VertexElement **, unsigned int *) = 0;
    virtual void *LockIndexBuffer(unsigned int *, unsigned int *) = 0;
    virtual void UnlockVertexBuffer() = 0;
    virtual void UnlockIndexBuffer() = 0;
    virtual bool SetVertexPositions(ECBase::ECDynArray<float> *positions) = 0;
    virtual bool SetColor(Math::VectorUA4f *value) = 0;
    virtual void ReplaceMesh(ECBase::ECString *name) = 0;
    virtual bool RebuildRenderMesh(unsigned count, void *vertexData, VertexElement *declaration) = 0;
};
} // namespace GraphicsStructures
