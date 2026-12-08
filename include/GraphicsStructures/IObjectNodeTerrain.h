#pragma once
// GraphicsStructures::IObjectNodeTerrain: the terrain node's interface over
// Graphics::IRenderableNode (45 slots: it makes slots 14, 18, 20, 21 and 22
// pure again, its destructor is slot 34 at 0x005B1FE0, and ten pure slots
// follow).
#include "Graphics/IRenderableNode.h"
#include "Multithreading/SynchSafePointer.h"
namespace Math { class Sphere; }
namespace Graphics
{
class Texture;
}

namespace GraphicsStructures
{
class VertexElement;
class IObjectNodeTerrain : public Graphics::IRenderableNode
{
  public:
    virtual Graphics::IBaseObject *GetOwnerObject() = 0;           // slot 14
    virtual bool SetMatrixParameter(ECBase::ECString *name, const float *matrix) = 0; // slot 18
    virtual unsigned char SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value) = 0; // slot 20
    virtual unsigned char SetFloatParameter(ECBase::ECString *name, float value) = 0;        // slot 21
    virtual bool SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture) = 0; // slot 22
    virtual ~IObjectNodeTerrain()
    {
    } // slot 34, 0x005B1FD0 (deleting 0x005B1FE0)
    virtual bool CreateMesh(void *vertices, unsigned int vertexCount, void *indices, unsigned int indexCount,
                            VertexElement *vertexDeclaration, int indexSize,
                            int unread) = 0;                                                                  // slot 35
    virtual void *LockVertexBuffer(unsigned int flags) = 0;                                                   // slot 36
    virtual void *LockIndexBuffer(unsigned int flags) = 0;                                                    // slot 37
    virtual void UnlockVertexBuffer() = 0;                                                                    // slot 38
    virtual void UnlockIndexBuffer() = 0;                                                                     // slot 39
    virtual bool CreateMaskTextures(int width, int height, const ECBase::ECString *nameV, const ECBase::ECString *nameA, const ECBase::ECString *nameA2) = 0;       // slot 40
    virtual void SetMaskTexture(const ECBase::ECString *name, Multithreading::SynchSafePointer<Graphics::Texture> texture) = 0; // slot 41
    virtual bool LockMaskTextures(int *width, int *height, int *pitch, void **bitsV, void **bitsA,
                                  void **bitsA2) = 0; // slot 42
    virtual bool UnlockMaskTextures() = 0;            // slot 43
    virtual void SetTransform(Math::Sphere *sphere) = 0;      // slot 44
};
} // namespace GraphicsStructures
