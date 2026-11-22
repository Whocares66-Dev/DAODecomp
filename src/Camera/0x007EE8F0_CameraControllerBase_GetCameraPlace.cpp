#include <xmmintrin.h>

class CameraRig;

struct __declspec(align(16)) Vector3 {
    float x, y, z;
};

namespace Math {
    struct __declspec(align(16)) Vector4f { float x, y, z, w; };
}
class CCObject {
public:
    char pad0[0x120];
    Math::Vector4f position;
};
class CameraControllerBase {
public:
    virtual void OnTargetChanged(void* a, void* b) = 0;
    virtual void OnZoomChanged(float zoom);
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
    virtual Vector3* GetPivotOffset(Vector3* out);
    CCObject* FindCreature(unsigned int id);
    Vector3* GetOrbitOffset(Vector3* out);
    Vector3* GetCameraPlace(Vector3* out);

    CameraRig* rig;
    unsigned int targetId;
};

// FUNCTION: 0x007EE8F0
Vector3* CameraControllerBase::GetCameraPlace(Vector3* out) {
    CCObject* target;
    unsigned int id = targetId;
    target = FindCreature(id);
    if (!target) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
    Vector3 pivot, orbit, sum;
    Vector3& p = *GetPivotOffset(&pivot);
    *(__m128*)&sum = _mm_add_ps(*(__m128*)&target->position, *(__m128*)&p);
    Vector3* o = GetOrbitOffset(&orbit);
    *(__m128*)&sum = _mm_add_ps(*(__m128*)o, *(__m128*)&sum);
    out->x = sum.x;
    out->y = sum.y;
    out->z = sum.z;
    return out;
}
