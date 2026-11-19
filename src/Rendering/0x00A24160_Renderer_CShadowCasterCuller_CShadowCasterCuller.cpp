namespace Graphics {
unsigned long long ParseMaterialCategories(const wchar_t* name);
}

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
};

struct Vec3f {
    float x, y, z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
    CShadowCasterCuller();
    virtual void SetCamera();
    virtual ~CShadowCasterCuller();
    virtual void TestNode();
    virtual void TestObject();
    virtual void TestSphere();
    Vec3f sunDirection;
    int pad2;
    unsigned long long terrainCategoryMask;
    float sweepLimit;
    float rangeSquared;
    Vec3f anchorPosition;
};

}

// FUNCTION: 0x00A24160
Renderer::CShadowCasterCuller::CShadowCasterCuller()
    : Renderer::IGenericMeshFrustumCuller(1)
{
    terrainCategoryMask = Graphics::ParseMaterialCategories(L"terrain");
}
