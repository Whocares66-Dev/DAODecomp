#pragma once
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures
{
class VertexElement;
class IObjectNodeMesh
{
  public:
    virtual ~IObjectNodeMesh()
    {
    }
    virtual void *LockVertexBuffer(void **, unsigned int *) = 0;
    virtual void *LockIndexBuffer(unsigned int *, unsigned int *) = 0;
    virtual void UnlockVertexBuffer() = 0;
    virtual void UnlockIndexBuffer() = 0;
    virtual bool SetVertexPositions(ECBase::ECDynArray<float> *positions) = 0;
    virtual bool SetColor(void *value) = 0;
    virtual void ReplaceMesh(void *name) = 0;
    virtual bool RebuildRenderMesh(unsigned count, void *vertexData, VertexElement *declaration) = 0;
};
} // namespace GraphicsStructures
