#pragma once
#include <xmmintrin.h>
namespace Math {
class CollisionObject { public: virtual ~CollisionObject() {} virtual void vf04(); virtual void vf08(); virtual void vf0C() = 0; virtual bool IntersectSegment(void*,void*,void*,void*,void*) = 0; virtual void SetMatrixA(void*); virtual void SetMatrixB(void*); };
class AABB : public CollisionObject { public: virtual void vf0C(); virtual bool IntersectSegment(void*,void*,void*,void*,void*); AABB(); void Merge(float*,float*); int pad[(0x140-4)/4]; };
}
class IObjectStandIn;
class IRenderable; class IObjectNode;
namespace Renderer {
struct Vec3f { float x,y,z; Vec3f():x(0),y(0),z(0) {} operator float*() { return &x; } };
__declspec(align(16)) struct Vec4f { float x,y,z,w; };
class ICuller {
public:
 virtual void SetCamera(void*); virtual void vf04(); virtual ~ICuller();
 virtual void FilterNodes(); virtual void FilterObjects();
 virtual bool TestNode(IRenderable*); virtual bool TestObject(IObjectStandIn*); virtual bool TestSphere(float*,float);
 int pad0[7];
};
class IGenericMeshFrustumCuller : public ICuller {
public:
 IGenericMeshFrustumCuller(int);
 virtual void SetCamera(void*); virtual void vf04(); virtual ~IGenericMeshFrustumCuller();
 virtual void FilterNodes(); virtual void FilterObjects();
 virtual bool TestNode(IRenderable*); virtual bool TestObject(IObjectStandIn*); virtual bool TestSphere(float*,float);
 bool MatchesCategory(void*);
 Math::AABB volume; char gap[0x10]; float planeData[32]; char rest[0xa0];
};
class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
 CShadowCasterCuller(); virtual void SetCamera(void*); virtual ~CShadowCasterCuller();
 virtual bool TestNode(IRenderable*); virtual bool TestObject(IObjectStandIn*); virtual bool TestSphere(float*,float);
 static bool __stdcall IsCasterCandidate(void*); bool IsCasterCandidate(IObjectNode*);
 bool IsSphereReachable(float*,float); bool SweepSphereAgainstPlane(float*,float*,int,float*,float);
 static float s_farPlaneScale, s_defaultCasterDistance;
 Vec3f sunDirection; int pad2; unsigned long long terrainCategoryMask; float sweepLimit, rangeSquared;
 Vec3f anchorPosition;
};
}



