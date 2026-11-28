#pragma once

namespace GraphicsStructures
{
class IObjectNodeMesh
{
  public:
    virtual ~IObjectNodeMesh();
    virtual void *LockVertexBuffer(void **, unsigned int *) = 0;
    virtual void *LockIndexBuffer(unsigned int *, unsigned int *) = 0;
    virtual void UnlockVertexBuffer() = 0;
    virtual void UnlockIndexBuffer() = 0;
    virtual void SetVertexPositions(void *) = 0;
    virtual bool SetColor(void *value) = 0;
    virtual void ReplaceMesh(void *name) = 0;
    virtual void RebuildRenderMesh() = 0;
};
} // namespace GraphicsStructures
