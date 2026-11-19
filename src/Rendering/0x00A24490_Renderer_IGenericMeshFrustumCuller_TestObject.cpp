// Candidate for 0x00A24490 Renderer::IGenericMeshFrustumCuller::TestObject.

__declspec(align(16)) struct Vec3 { float x, y, z, w; };

class IObjectStandIn {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual bool vf1C(Vec3* center, float* radius);
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual unsigned int vfA0(); virtual unsigned int vfA4();
};

namespace Renderer {
class ICuller {
public:
    virtual void SetCamera() = 0;
    virtual void vf04() = 0;
    virtual ~ICuller();
    virtual void FilterNodes() = 0;
    virtual void FilterObjects() = 0;
    virtual void TestNode() = 0;
    virtual bool TestObject(IObjectStandIn* object) = 0;
    virtual bool TestSphere(Vec3* center, float radius) = 0;
    int pad04[(0x20 - 4) / 4];
};

class IGenericMeshFrustumCuller : public ICuller {
public:
    virtual void SetCamera();
    virtual void vf04();
    virtual ~IGenericMeshFrustumCuller();
    virtual void FilterNodes();
    virtual void FilterObjects();
    virtual void TestNode();
    virtual bool TestObject(IObjectStandIn* object);
    virtual bool TestSphere(Vec3* center, float radius);
    int pad1[(0x290 - 0x20) / 4];
};
}

// FUNCTION: 0x00A24490
bool Renderer::IGenericMeshFrustumCuller::TestObject(IObjectStandIn* object)
{
    if (object != 0) {
        Vec3 center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->vf1C(&center, &radius)) {
            if (!TestSphere(&center, radius))
                return false;
        }
        return true;
    }
    return false;
}
