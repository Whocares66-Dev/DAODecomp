#pragma once
#include "Renderer/IGenericMeshFrustumCuller.h"
#include "Math/Vector3.h"
class IObjectNode;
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
    virtual bool TestNode(IRenderable *);
    virtual bool TestObject(IObjectStandIn *);
    virtual bool TestSphere(float *, float);
    static bool __stdcall IsCasterCandidate(void *);
    bool IsCasterCandidate(IObjectNode *);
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
