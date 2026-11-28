#pragma once
// GraphicsStructures::IObjectNodeTerrain: the terrain node's interface over
// Graphics::IRenderableNode (45 slots: it makes slots 14, 18, 20, 21 and 22
// pure again, its destructor is slot 34 at 0x005B1FE0, and ten pure slots
// follow).
#include "Graphics/IRenderableNode.h"

namespace GraphicsStructures
{
class IObjectNodeTerrain : public Graphics::IRenderableNode
{
  public:
    virtual Graphics::IBaseObject *GetOwnerObject() = 0; // slot 14
    virtual void slot12(void *) = 0;                     // slot 18
    virtual unsigned char SetVectorParameter(void *name,
                                             void *value) = 0; // slot 20
    virtual unsigned char SetFloatParameter(void *name,
                                            float value) = 0;        // slot 21
    virtual bool SetTextureParameter(void *name, void *texture) = 0; // slot 22
    virtual ~IObjectNodeTerrain();                                   // slot 34, 0x005B1FD0 (deleting 0x005B1FE0)
    virtual bool CreateMesh(void *vertices, unsigned int vertexCount, void *indices, unsigned int indexCount,
                            void *vertexDeclaration, int indexSize,
                            int unread) = 0; // slot 35
    virtual void vf90() = 0;                 // slot 36
    virtual void vf94() = 0;                 // slot 37
    virtual void vf98() = 0;                 // slot 38
    virtual void vf9C() = 0;                 // slot 39
    virtual void vfA0() = 0;                 // slot 40
    virtual void vfA4() = 0;                 // slot 41
    virtual void vfA8() = 0;                 // slot 42
    virtual void vfAC() = 0;                 // slot 43
    virtual void vfB0() = 0;                 // slot 44
};
} // namespace GraphicsStructures
