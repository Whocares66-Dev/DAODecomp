namespace Math {
class AABB {
public:
    virtual ~AABB();
    int pad0[(0x110 - 4) / 4];
    float f130, f134;
    float f138;
    int pad13c;
    float f140, f144, f148;
    int pad14c;
    float f150, f154, f158;
    int pad15c;
};

class Plane {
public:
    Plane();
    ~Plane();
    float pad[8];
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Renderer {
struct Vec4f {
    float x, y, z;
    int pad;
};

class ICuller {
public:
    __forceinline ICuller(int k) {
        Math::AABB* vol = (Math::AABB*)volumeRaw;
        kind = k;
        flagsMask = 0;
        vol->f130 = 0.0;
        vol->f134 = 0.0;
        new (vol) Math::AABB();
        vol->f138 = 0.0;
        vol->f140 = 0.0;
        vol->f144 = 0.0;
        vol->f148 = 0.0;
        vol->f150 = 0.0;
        vol->f154 = 0.0;
        vol->f158 = 0.0;
    }
    virtual void SetCamera();
    virtual void vf04();
    virtual ~ICuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    int pad04[3];
    int kind;
    unsigned int flagsMask;
    int pad18[2];
    int volumeRaw[0x140 / 4];
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    IGenericMeshFrustumCuller(int kind);
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    Math::Plane frustumPlanes[6];
    bool isPerspective;
    int pad224[3];
    Vec4f cameraPosition;
    Vec4f cameraForward;
    Vec4f cameraRight;
    Vec4f cameraUp;
    float tanSideWide;
    float tanSideHigh;
    float secSideWide;
    float secSideHigh;
    float nearDistance;
    float farDistance;
};
}

// FUNCTION: 0x00A23FD0
Renderer::IGenericMeshFrustumCuller::IGenericMeshFrustumCuller(int kind)
    : Renderer::ICuller(kind)
{
    cameraPosition.x = 0.0;
    cameraPosition.y = 0.0;
    cameraPosition.z = 0.0;
    cameraForward.x = 0.0;
    cameraForward.y = 0.0;
    cameraForward.z = 0.0;
    cameraRight.x = 0.0;
    cameraRight.y = 0.0;
    cameraRight.z = 0.0;
    cameraUp.x = 0.0;
    cameraUp.y = 0.0;
    cameraUp.z = 0.0;
}

