#include "Math/Vector3.h"
#include "Quaternion.h"
#include "CCObject.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <xmmintrin.h>





struct LookAt {
    unsigned char GetModelEyePlacementThiscall(void* a1, void* a2, void* a3, void* a4, void* a5);
    void GetObjectEyePlacement(CCObject* object, float* outPos, float* outRot, float* outUp, void* aimInfo);
};

// FUNCTION: 0x006CABF0
void LookAt::GetObjectEyePlacement(CCObject* object, float* outPos, float* outRot, float* outUp, void* aimInfo)
{
    __declspec(align(16)) Vector3 v;
    if (GetModelEyePlacementThiscall(object->CCObject::GetModelObject(), outPos, outRot, outUp, aimInfo))
        return;
    if (outPos != 0) {
        *(__m128*)outPos = object->position.v;
    }
    if (outRot != 0) {
        Quaternion q;
        v.x = object->orientation.x;
        v.y = object->orientation.y;
        v.z = object->orientation.z;
        Quaternion* r = Quaternion::FromYawPitchRoll(&q, Vector3::ToAngle(v), Vector3::Elevation(&v), 0.0f);
        outRot[0] = r->x;
        outRot[1] = r->y;
        outRot[2] = r->z;
        outRot[3] = r->w;
    }
    if (outUp != 0) {
        const float* p = (const float*)Math::VectorUA4f::UnitW();
        outUp[0] = p[0];
        outUp[1] = p[1];
        outUp[2] = p[2];
        outUp[3] = p[3];
    }
}
