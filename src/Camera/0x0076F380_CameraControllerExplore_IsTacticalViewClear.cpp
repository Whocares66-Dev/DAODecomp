#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class World {
public:
    bool IsRayClear(const Math::Vector4f& from, const Math::Vector4f& to, unsigned int arg3, float mask);
};

struct ExoApp {
    char pad0[0x10C];
    World* world;
};
extern ExoApp* g_clientExoApp;

class CameraRig {
public:
    Math::Vector4f& GetOrbitPlace(Math::Vector4f& out);
    bool IsSphereClear(const Math::Vector4f& position, bool wide);
};

class CameraControllerBase {
public:
    virtual void OnTargetChanged(void* target, void* p2) = 0;
    virtual void OnZoomChanged();
    virtual bool IsTacticalCamera();
    virtual bool IsTacticalView();
    virtual ~CameraControllerBase();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    virtual void SnapToTarget();
    virtual void ResetBehind();
    virtual void vf28();
    virtual void GetModeName() = 0;
    virtual void GetFocus() = 0;
    virtual void* GetPivotOffset(void* out);

    CameraRig* rig;
    int pad0[(0x70 - 0x08) / 4];
};

class CameraControllerExplore : public CameraControllerBase {
public:
    bool IsTacticalViewClear(bool wide);

    Math::Vector4f focus;
    char pad1[0x1D];
    unsigned char roomLevel;
};

// FUNCTION: 0x0076F380
bool CameraControllerExplore::IsTacticalViewClear(bool wide)
{
    if (roomLevel)
        return true;
    Math::Vector4f pos;
    rig->GetOrbitPlace(pos);
    CameraRig* r = rig;
    if (r->IsSphereClear(pos, wide)) {
        World* w = g_clientExoApp->world;
        if (!wide)
            return true;
        Math::Vector4f tmp;
        float* pfVar2 = (float*)GetPivotOffset(&tmp);
        Math::Vector4f to;
        *(__m128*)&to = _mm_add_ps(*(__m128*)&focus, *(__m128*)pfVar2);
        if (w->IsRayClear(pos, to, 0x20, 0.0f))
            return true;
    }
    return false;
}
