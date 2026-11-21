#include "Math/Plane.h"  // verified class header (tools/adopt.py)
namespace Math {
class CollisionObject { public: virtual ~CollisionObject() {} int pad0[(0x110 - 4) / 4]; float f130, f134, f138; int pad13c; float f140, f144, f148; int pad14c; float f150, f154, f158; int pad15c; };

}
namespace Renderer {
struct Vec4f { float x, y, z; int pad; };
class ICuller {
public:
    virtual void SetCamera(); virtual void vf04(); virtual ~ICuller() {}
    virtual void FilterNodes(); virtual void FilterObjects(); virtual void TestNode(); virtual void TestObject(); virtual void TestSphere();
    int pad04[3]; int kind; unsigned int flagsMask; int pad18[2]; Math::CollisionObject volume;
};
class IGenericMeshFrustumCuller : public ICuller {
public:
    virtual void SetCamera(); virtual void vf04(); virtual ~IGenericMeshFrustumCuller(); virtual void FilterNodes(); virtual void FilterObjects(); virtual void TestNode(); virtual void TestObject(); virtual void TestSphere();
    Math::Plane frustumPlanes[6]; bool isPerspective; int pad224[3]; Vec4f cameraPosition, cameraForward, cameraRight, cameraUp; float tanSideWide, tanSideHigh, secSideWide, secSideHigh, nearDistance, farDistance;
};
}
// FUNCTION: 0x00A240D0
Renderer::IGenericMeshFrustumCuller::~IGenericMeshFrustumCuller() {}


