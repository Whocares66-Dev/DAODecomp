#include "LookAt.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector3.h"
#include "CCObject.h"
#include "Math/Vector4f.h"
#include <math.h>
#include "LookAt/PartConfig.h"
#include "CRules.h"
#include "PartLookAtController.h"

extern float DAT_00c390a0;

extern float DAT_00c390a4;

extern float DAT_00c390a8;

extern float DAT_00c390ac;

extern float DAT_00c390b0;

extern float DAT_00c390b4;

extern float DAT_00c390b8;

extern float DAT_00c390bc;

extern float DAT_00c390c0;

extern float DAT_00c390c4;

extern float DAT_00c390c8;

extern float DAT_00c390cc;

extern float DAT_00c390d0;

extern float DAT_00c390d4;

extern float DAT_00c390d8;

extern float DAT_00c390dc;

extern float DAT_00c390e0;

extern float DAT_00c39104;

extern float DAT_00c39108;

extern float DAT_00c3910c;

extern float DAT_00c39110;

extern float DAT_00c39114;

extern float DAT_00c39118;

extern float DAT_00c39138;

extern float DAT_00c3913c;

extern float DAT_00c39140;

extern float DAT_00c39144;

extern float DAT_00c39148;

extern float DAT_00c3914c;

extern float DAT_00c3916c;

extern float DAT_00c39170;

extern float DAT_00c39174;

extern float DAT_00c39178;

extern float DAT_00c3917c;

extern float DAT_00c39180;

extern float DAT_00c3914C;

extern float DAT_00c3913C;

extern float DAT_00c3917C;

extern float DAT_00c3916C;

extern double DAT_00af0e50;

extern CRules* g_rules;

// From src/Animation/0x006C9E60_LookAt_Disable.cpp
// FUNCTION: 0x006C9E60
void LookAt::Disable()
{
    if (state != 0) {
        state = 2;
        dirty = 1;
    }
}

// From src/Animation/0x006C9EF0_LookAt_StartPartClips.cpp
// FUNCTION: 0x006C9EF0
void LookAt::StartPartClips()
{
    eyesController.StartClips();
    headController.StartClips();
    bodyController.StartClips();
}

// From src/Animation/0x006C9F80_LookAt_InitState.cpp
// FUNCTION: 0x006C9F80
void LookAt::InitState()
{
    unsigned char one = 1;
    followEyes = one;
    followHead = one;
    followBody = 0;
    shotFollowEyes = one;
    shotFollowHead = one;
    shotFollowBody = 0;
    shotLoaded = 0;
    state = 0;
    hasTarget = 0;
    keepEyeOffsetRotation = 0;
    glanceCountdownMs = 0;
    enabled = one;
    dirty = one;
    targetSlots[0] = -1;
    targetSlots[1] = -1;
    targetSlots[2] = -1;
    targetSlots[3] = -1;
}

// From src/Animation/0x006CA040_LookAt_SetEyePlacement.cpp
// FUNCTION: 0x006CA040
void LookAt::SetEyePlacement(void *eyePosition, void *rotation, void *offset)
{
    if (eyePosition != 0) {
        *(__m128 *)&this->eyePosition = *(__m128 *)eyePosition;
    }
    if (rotation != 0) {
        eyeRotation.x = ((float *)rotation)[0];
        eyeRotation.y = ((float *)rotation)[1];
        eyeRotation.z = ((float *)rotation)[2];
        eyeRotation.w = ((float *)rotation)[3];
    }
    if (offset != 0) {
        eyeOffsetRotation.x = ((float *)offset)[0];
        eyeOffsetRotation.y = ((float *)offset)[1];
        eyeOffsetRotation.z = ((float *)offset)[2];
        eyeOffsetRotation.w = ((float *)offset)[3];
    }
    Quaternion product;
    Quaternion* p = Quaternion::Multiply(&product, eyeRotation, eyeOffsetRotation);
    float* src = (float*)p;
    float* dst = (float*)&eyeOrientation;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dirty = 1;
}

// From src/Animation/0x006CA130_LookAt_ClearEyeOffsetRotation.cpp
// FUNCTION: 0x006CA130
void LookAt::ClearEyeOffsetRotation()
{
    SetEyePlacement(0, 0, (void*)Math::VectorUA4f::UnitW());
}

// FUNCTION: 0x006CAAD0
unsigned char LookAt::GetModelEyePlacementThiscall(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    int r = GetModelEyePlacement(this, a1, (Quaternion *)(a2), (Quaternion *)(a3), (Quaternion *)(a4), (LookAt::AimInfo *)(a5));
    return (unsigned char)r;
}

// From src/Animation/0x006CAB00_LookAt_Enable.cpp
// FUNCTION: 0x006CAB00
void LookAt::Enable()
{
    if (state != 1) {
        state = 1;
        dirty = 1;
        Apply(0.0f, false);
        eyesController.speed = -1.0f;
        headController.speed = -1.0f;
        bodyController.speed = -1.0f;
    }
}

// From src/Animation/0x006CABF0_LookAt_GetObjectEyePlacement.cpp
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

// From src/Animation/0x007F5FB0_LookAt_ApplyDegreeTuning.cpp
// FUNCTION: 0x007F5FB0
void __cdecl LookAt::ApplyDegreeTuning()
{
    if (LookAt::s_degreeTuningEnabled != 0) {
        DAT_00c3910c = LookAt::s_limitsRadians[0] * 0.017453279346227646;
        DAT_00c39110 = DAT_00c390a0 * 0.017453279346227646;
        DAT_00c39114 = cos((float)(DAT_00c390a4 * 0.017453279346227646 * 0.5));
        DAT_00c39118 = cos((float)(DAT_00c390a8 * 0.017453279346227646 * 0.5));
        DAT_00c39104 = DAT_00c390ac * 0.017453279346227646;
        DAT_00c39108 = DAT_00c390b0 * 0.017453279346227646;
        DAT_00c39140 = DAT_00c390b4 * 0.017453279346227646;
        DAT_00c39144 = DAT_00c390b8 * 0.017453279346227646;
        DAT_00c39148 = cos((float)(DAT_00c390bc * 0.017453279346227646 * 0.5));
        DAT_00c3914c = cos((float)(DAT_00c390c0 * 0.017453279346227646 * 0.5));
        DAT_00c39138 = DAT_00c390c4 * 0.017453279346227646;
        DAT_00c3913c = DAT_00c390c8 * 0.017453279346227646;
        DAT_00c39174 = DAT_00c390cc * 0.017453279346227646;
        DAT_00c39178 = DAT_00c390d0 * 0.017453279346227646;
        DAT_00c3917c = cos((float)(DAT_00c390d4 * 0.017453279346227646 * 0.5));
        DAT_00c39180 = cos((float)(DAT_00c390d8 * 0.017453279346227646 * 0.5));
        DAT_00c3916c = DAT_00c390dc * 0.017453279346227646;
        DAT_00c39170 = DAT_00c390e0 * 0.017453279346227646;
    }
}

// From src/Animation/0x007F6170_LookAt_ComputeLimitsInDegrees.cpp
// FUNCTION: 0x007F6170
void __cdecl LookAt::ComputeLimitsInDegrees()
{
    float t;
    LookAt::s_limitsRadians[0] = (float)(DAT_00c3910c * DAT_00af0e50);
    LookAt::s_limitsRadians[1] = (float)(DAT_00c39110 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c39114);
    LookAt::s_limitsRadians[2] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c39118);
    LookAt::s_limitsRadians[3] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[4] = (float)(DAT_00c39104 * DAT_00af0e50);
    LookAt::s_limitsRadians[5] = (float)(DAT_00c39108 * DAT_00af0e50);
    LookAt::s_limitsRadians[6] = (float)(DAT_00c39140 * DAT_00af0e50);
    LookAt::s_limitsRadians[7] = (float)(DAT_00c39144 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c39148);
    LookAt::s_limitsRadians[8] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c3914C);
    LookAt::s_limitsRadians[9] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[10] = (float)(DAT_00c39138 * DAT_00af0e50);
    LookAt::s_limitsRadians[11] = (float)(DAT_00c3913C * DAT_00af0e50);
    LookAt::s_limitsRadians[12] = (float)(DAT_00c39174 * DAT_00af0e50);
    LookAt::s_limitsRadians[13] = (float)(DAT_00c39178 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c3917C);
    LookAt::s_limitsRadians[14] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c39180);
    LookAt::s_limitsRadians[15] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[16] = (float)(DAT_00c3916C * DAT_00af0e50);
    LookAt::s_limitsRadians[17] = (float)(DAT_00c39170 * DAT_00af0e50);
}

// From src/Animation/0x007F62F0_LookAt_EnsureConfigsLoaded.cpp
// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0) {
        C2DASource* gdaTable = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0xe5));
        if (gdaTable != 0) {
            unsigned int rowId = 0;
            PartConfig* cfg = s_partConfigs;
            int remaining = 3;
            do {
                cfg->Load(gdaTable, rowId);
                rowId = rowId + 1;
                cfg = cfg + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
        return;
    }
    return;
}

// From src/Animation/0x007F6350_LookAt_GetPartConfig.cpp
// FUNCTION: 0x007F6350
LookAt::PartConfig* __cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[0] + row;
}
