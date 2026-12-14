#pragma once
#include <vector>
#include "Math/AABB.h"
namespace Graphics
{
class IRenderable;
class IRenderableNode;
} // namespace Graphics
namespace Renderer
{
class ICameraInternal;
// The culling interface: kind +0x10, category mask +0x14, then the culled volume's
// AABB at +0x20. Both implementations (IGenericMeshFrustumCuller 0x00A23FD0,
// CShadowCasterCuller 0x00A24160) are created by Create 0x00A24220. The
// destructor is inline: the out-of-line copy 0x00A23F90 is emitted by
// IGenericMeshFrustumCuller.cpp (annotated by name).
class ICuller
{
  public:
    ICuller(int k) : kind(k), flagsMask(0), volume()
    {
    }
    virtual void SetCamera(ICameraInternal *) = 0;
    virtual void vf04() = 0;
    virtual ~ICuller()
    {
    }
    virtual void FilterNodes(std::vector<Graphics::IRenderableNode *> *,
                             std::vector<Graphics::IRenderableNode *> *) = 0;
    virtual void FilterObjects(std::vector<Graphics::IRenderable *> *, std::vector<Graphics::IRenderable *> *) = 0;
    virtual bool TestNode(Graphics::IRenderableNode *) = 0;
    virtual bool TestObject(Graphics::IRenderable *) = 0;
    virtual bool TestSphere(const Math::Vector4f *center, float radius) = 0;
    static ICuller *__cdecl Create(int kind);
    int kind;
    unsigned int flagsMask;
    Math::AABB volume;
};
} // namespace Renderer
