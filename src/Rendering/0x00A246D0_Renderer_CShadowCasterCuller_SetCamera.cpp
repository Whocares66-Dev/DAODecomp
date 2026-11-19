namespace Graphics {
class ISceneInstance {
public:
    void* GetManager(int kind);
};

class IGraphics {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual ISceneInstance* vf24();
};
}

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    static float* NormalizedXYZ(float* out, float* in);
};
}

namespace Renderer {

class LightManagerDefault {
public:
    bool GetShadowDirection(float* out);
};

class ICamera {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34();
    virtual void vf38(float* out);
    virtual void vf3C();
    virtual float vf40();
};

class IGenericMeshFrustumCuller {
public:
    virtual void SetCamera(void* camera);
    int pad1[(0x290 - 4) / 4];
};

struct Vec3f {
    float x, y, z;
};

class CShadowCasterCuller : public IGenericMeshFrustumCuller {
public:
    virtual void SetCamera(void* camera);
    static float s_farPlaneScale;
    static float s_defaultCasterDistance;
    Vec3f sunDirection;
    int pad2;
    unsigned long long terrainCategoryMask;
    float sweepLimit;
    float rangeSquared;
    Vec3f anchorPosition;
};

}

extern Graphics::IGraphics* g_graphics;

// FUNCTION: 0x00A246D0
void Renderer::CShadowCasterCuller::SetCamera(void* camera)
{
    IGenericMeshFrustumCuller::SetCamera(camera);
    __declspec(align(16)) Math::Vector4f local;
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = 0.0f;
    local.w = 1.0f;
    __declspec(align(16)) Math::Vector4f out;
    Renderer::LightManagerDefault* mgr = (Renderer::LightManagerDefault*)g_graphics->vf24()->GetManager(1);
    if (mgr != 0) {
        mgr->GetShadowDirection((float*)&local);
    }
    float* pfVar1 = Math::Vector4f::NormalizedXYZ((float*)&out, (float*)&local);
    if ((float*)&local != pfVar1) {
        *(Math::Vector4f*)&local = *(Math::Vector4f*)pfVar1;
    }
    sunDirection.x = local.x;
    sunDirection.y = local.y;
    sunDirection.z = local.z;
    Renderer::ICamera* cam = (Renderer::ICamera*)camera;
    float t = cam->vf40() * s_farPlaneScale;
    rangeSquared = t * t;
    sweepLimit = s_defaultCasterDistance;
    cam->vf38((float*)&anchorPosition);
}
