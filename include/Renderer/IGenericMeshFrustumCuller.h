#pragma once
#include <vector>
#include <math.h>
#include <xmmintrin.h>
#include "Math/Plane.h"
#include "Math/Vector4f.h"
#include "Renderer/ICuller.h"

namespace Graphics
{
class IBaseObject;
}
namespace Renderer
{
class ICameraInternal;
class IGenericMeshFrustumCuller : public ICuller
{
  public:
    IGenericMeshFrustumCuller(int kind);
    virtual void SetCamera(ICameraInternal *);
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes(std::vector<Graphics::IRenderableNode *> *, std::vector<Graphics::IRenderableNode *> *);
    virtual void FilterObjects(std::vector<Graphics::IRenderable *> *, std::vector<Graphics::IRenderable *> *);
    virtual bool TestNode(Graphics::IRenderableNode *);
    virtual bool TestObject(Graphics::IRenderable *);
    virtual bool TestSphere(const Math::Vector4f *center, float radius);
    bool MatchesCategory(Graphics::IBaseObject *); // 0x00A247B0
    Math::Plane frustumPlanes[6];
    bool isPerspective;
    Math::Vector4f cameraPosition, cameraForward, cameraRight, cameraUp;
    float tanSideWide, tanSideHigh, secSideWide, secSideHigh, nearDistance, farDistance;
};
} // namespace Renderer
