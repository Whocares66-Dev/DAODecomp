namespace Math {
struct AABB {
    void Merge(float* lo, float* hi);
};
}

namespace Renderer {

struct Vec3f {
    float x, y, z;
};

class ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~ICuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    int pad0[(0x20 - 4) / 4];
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
    int pad1[(0x290 - 0x20) / 4];
};

class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
    CShadowCasterCuller();
    virtual void SetCamera();
    virtual ~CShadowCasterCuller();
    virtual void TestNode();
    virtual void TestObject();
    virtual bool TestSphere(float* center, float radius);
    bool IsSphereReachable(float* center, float radius);
    Vec3f sunDirection;
    int pad2;
    unsigned long long terrainCategoryMask;
    float sweepLimit;
    float rangeSquared;
    Vec3f anchorPosition;
};

}

// FUNCTION: 0x00A24D30
bool Renderer::CShadowCasterCuller::TestSphere(float* center, float radius)
{
    bool reachable = IsSphereReachable(center, radius);
    if (reachable) {
        __declspec(align(16)) struct Box { Renderer::Vec3f hi; int pad; Renderer::Vec3f lo; } box;
        box.lo.x = center[0] - radius;
        box.lo.y = center[1] - radius;
        box.lo.z = center[2] - radius;
        box.hi.x = center[0] + radius;
        box.hi.y = center[1] + radius;
        box.hi.z = center[2] + radius;
        Math::AABB* volume = (Math::AABB*)&this->pad1[0];
        volume->Merge((float*)&box.lo, (float*)&box.hi);
        return true;
    }
    return false;
}
