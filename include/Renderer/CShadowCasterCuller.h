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
    virtual bool TestSphere(const Math::Vector4f *center, float radius);
    bool IsCasterCandidate(GraphicsStructures::ObjectNodeMesh *node); // 0x00A23F50 (this unused)
    bool IsSphereReachable(const Math::Vector4f *center, float radius);
    bool SweepSphereAgainstPlane(float *outLo, float *outHi, int plane, const Math::Vector4f *point, float radius);
    static float s_farPlaneScale, s_defaultCasterDistance;
    Vector3 sunDirection;
    unsigned long long terrainCategoryMask;
    float sweepLimit, rangeSquared;
    Math::Vector4f anchorPosition; // +0x2B0, loaded with movaps by IsSphereReachable
};
} // namespace Renderer
