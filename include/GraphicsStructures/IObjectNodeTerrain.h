#pragma once
// GraphicsStructures::IObjectNodeTerrain: the terrain node's interface over
// Graphics::IRenderableNode (45 slots: it makes slots 14, 18, 20, 21 and 22
// pure again, its destructor is slot 34 at 0x005B1FE0, and ten pure slots
// follow).
#include "Graphics/IRenderableNode.h"
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class Texture;
}

namespace GraphicsStructures
{
class IObjectNodeTerrain : public Graphics::IRenderableNode
{
  public:
    virtual Graphics::IBaseObject *GetOwnerObject() = 0;           // slot 14
    virtual bool SetMatrixParameter(void *name, void *matrix) = 0; // slot 18
    virtual unsigned char SetVectorParameter(void *name,
                                             void *value) = 0; // slot 20
    virtual unsigned char SetFloatParameter(void *name,
                                            float value) = 0;        // slot 21
    virtual bool SetTextureParameter(void *name, void *texture) = 0; // slot 22
    virtual inline ~IObjectNodeTerrain();                                   // slot 34, 0x005B1FD0 (deleting 0x005B1FE0)
    virtual bool CreateMesh(void *vertices, unsigned int vertexCount, void *indices, unsigned int indexCount,
                            void *vertexDeclaration, int indexSize,
                            int unread) = 0;                                                               // slot 35
    virtual void *LockVertexBuffer(unsigned int flags) = 0;                                                // slot 36
    virtual void *LockIndexBuffer(unsigned int flags) = 0;                                                 // slot 37
    virtual void UnlockVertexBuffer() = 0;                                                                 // slot 38
    virtual void UnlockIndexBuffer() = 0;                                                                  // slot 39
    virtual bool CreateMaskTextures(int width, int height, void *nameV, void *nameA, void *nameA2) = 0;    // slot 40
    virtual void SetMaskTexture(void *name, Multithreading::SynchSafePointer<Graphics::Texture> texture) = 0; // slot 41
    virtual bool LockMaskTextures(int *width, int *height, int *pitch, void **bitsV, void **bitsA,
                                  void **bitsA2) = 0; // slot 42
    virtual bool UnlockMaskTextures() = 0;            // slot 43
    virtual void SetTransform(void *sphere) = 0;      // slot 44
};
} // namespace GraphicsStructures
