#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x, y, z;
    static float __cdecl Elevation(const Vector3* v);
    static float ToAngle(const Vector3& v);
};

struct __declspec(align(16)) Quaternion {
    float x, y, z, w;
    static Quaternion* __cdecl FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static void* UnitW();
};
}

struct CCObject {
    char pad0[0x120];
    __m128 targetPosition;
    float unk130;
    float unk134;
    float unk138;
    void* GetModelObject();
};

struct LookAt {
    unsigned char GetModelEyePlacementThiscall(void* a1, void* a2, void* a3, void* a4, void* a5);
    void GetObjectEyePlacement(CCObject* object, float* outPos, float* outRot, float* outUp, void* aimInfo);
};

// FUNCTION: 0x006CABF0
void LookAt::GetObjectEyePlacement(CCObject* object, float* outPos, float* outRot, float* outUp, void* aimInfo)
{
    Vector3 v;
    if (GetModelEyePlacementThiscall(object->GetModelObject(), outPos, outRot, outUp, aimInfo))
        return;
    if (outPos != 0) {
        *(__m128*)outPos = object->targetPosition;
    }
    if (outRot != 0) {
        Quaternion q;
        v.x = object->unk130;
        v.y = object->unk134;
        v.z = object->unk138;
        Quaternion* r = Quaternion::FromYawPitchRoll(&q, Vector3::ToAngle(v), Vector3::Elevation(&v), 0.0f);
        outRot[0] = r->x;
        outRot[1] = r->y;
        outRot[2] = r->z;
        outRot[3] = r->w;
    }
    if (outUp != 0) {
        float* p = (float*)Math::Vector4f::UnitW();
        outUp[0] = p[0];
        outUp[1] = p[1];
        outUp[2] = p[2];
        outUp[3] = p[3];
    }
}
