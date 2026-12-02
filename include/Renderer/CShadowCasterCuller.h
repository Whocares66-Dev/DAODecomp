#pragma once
#include "Renderer/IGenericMeshFrustumCuller.h"
#include "Math/Vector3.h"
namespace GraphicsStructures
{
class ObjectNodeMesh;
}
namespace Renderer
{
class CShadowCasterCuller : public IGenericMeshFrustumCuller
{
  public:
    CShadowCasterCuller();
    virtual void SetCamera(ICameraInternal *);
    virtual ~CShadowCasterCuller()
    {
    }
    virtual bool TestNode(Graphics::IRenderableNode *);
    virtual bool TestObject(Graphics::IRenderable *);
    virtual bool TestSphere(float *, float);
    bool IsCasterCandidate(GraphicsStructures::ObjectNodeMesh *node); // 0x00A23F50 (this unused)
    bool IsSphereReachable(float *, float);
    bool SweepSphereAgainstPlane(float *, float *, int, float *, float);
    static float s_farPlaneScale, s_defaultCasterDistance;
    Vector3 sunDirection;
    int pad2;
    unsigned long long terrainCategoryMask;
    float sweepLimit, rangeSquared;
    Vector3 anchorPosition;
};
} // namespace Renderer
