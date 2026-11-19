namespace Math {
struct AABB {
    void Merge(float* lo, float* hi);
};
}

__declspec(align(16)) struct Vec3 { float x, y, z, w; };

class IObjectStandIn {
public:
    virtual void vf00(); virtual void vf04(); virtual void* vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual bool vf1C(float* center, float* radius);
};

class ISubObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10();
    virtual void vf14(float* a, float* b, int c);
};

struct ISubHolder {
    void* pad0;
    ISubObject sub;
};

namespace Renderer {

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
    bool MatchesCategory(IObjectStandIn* object);
};

class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
    CShadowCasterCuller();
    virtual void SetCamera();
    virtual ~CShadowCasterCuller();
    virtual void TestNode();
    virtual bool TestObject(IObjectStandIn* object);
    virtual bool TestSphere(float* center, float radius);
    bool IsSphereReachable(float* center, float radius);
};

}

// FUNCTION: 0x00A24DB0
bool Renderer::CShadowCasterCuller::TestObject(IObjectStandIn* object)
{
    if (object != 0) {
        Vec3 center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->vf1C((float*)&center, &radius)) {
            if (!IsSphereReachable((float*)&center, radius)) {
                return false;
            }
            char* q = (char*)object - 4;
            IObjectStandIn* sub = (q != 0) ? (IObjectStandIn*)(q + 8) : 0;
            if (!MatchesCategory(sub)) {
                Vec3 b;
                Vec3 a;
                b.x = 0.0f; b.y = 0.0f; b.z = 0.0f;
                a.x = 0.0f; a.y = 0.0f; a.z = 0.0f;
                ISubHolder* h = (ISubHolder*)object->vf08();
                h->sub.vf14((float*)&b.x, (float*)&a.x, 1);
                Math::AABB* volume = (Math::AABB*)&this->pad1[0];
                volume->Merge((float*)&b.x, (float*)&a.x);
            }
        }
        return true;
    }
    return false;
}
