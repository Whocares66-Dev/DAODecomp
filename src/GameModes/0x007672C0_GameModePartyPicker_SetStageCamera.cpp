#include <intrin.h>
#include <xmmintrin.h>
#include "GameModePartyPicker.h"
#include "CameraRig.h"
#include "CCCreature.h"
#include "Graphics/ISceneInstance.h"
#include "Quaternion.h"

static __forceinline void SetVec(Math::Vector4f& v, float xx, float yy, float zz) {
    v.x = xx;
    v.y = yy;
    v.z = zz;
}

#include <emmintrin.h>
union PackedValue { __m128d doubles; __m128 floats; };
static __forceinline __m128 DifferenceOfPackedPoints(__m128d end, __m128d origin)
{
    PackedValue a, b;
    a.doubles = origin;
    b.doubles = end;
    return _mm_sub_ps(b.floats, a.floats);
}

// FUNCTION: 0x007672C0
void GameModePartyPicker::SetStageCamera() {
    static float s_fieldOfView = 30.0f;
    static float s_distanceNarrow = 7.75f;
    static float s_distanceWide = 7.0f;
    static float s_sideOffset = -0.5f;
    static float s_heightOffset = 2.5f;

    cameraRig->ClearBehaviours();
    cameraRig->SetCollisionMode(0, true);
    cameraRig->SetFOV(s_fieldOfView, 0.0f, 0);

    Math::Vector4f forward, center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    SetVec(forward, 1.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < entries.InlineSize(); ++i) {
        if (entries[i].isLeader) {
            __m128 facing = entries[i].clone->orientation.v;
            _ReadBarrier();
            forward.v = facing;
            center.v = entries[i].clone->position.v;
            break;
        }
    }

    float distance = s_distanceNarrow;
    Graphics::ICamera* camera = static_cast<Graphics::ICamera*>(static_cast<Graphics::ISceneInstance*>(stageScene)->GetCamera());
    if (camera && camera->GetAspectRatio() >= 1.600000023841858)
        distance = s_distanceWide;

    Math::Vector4f side, height, lateral, pos;
    {
        float zero = 0.0f;
        SetVec(side, forward.y - forward.z * zero, forward.z * zero - forward.x,
               forward.x * zero - forward.y * zero);
        height.x = 0.0f;
        height.y = 0.0f;
        height.z = s_heightOffset;
        lateral.x = (volatile float&)side.x * s_sideOffset;
        lateral.y = s_sideOffset * side.y;
        lateral.z = s_sideOffset * side.z;
        side.x = distance * forward.x;
        side.y = distance * forward.y;
        side.z = distance * forward.z;
        pos.v = _mm_add_ps(_mm_add_ps(_mm_add_ps(side.v, center.v), lateral.v), height.v);
        cameraRig->SetPosition(&pos, 0.0f, 0);
    }

    height.x = 0.0f;
    PackedValue origin;
    origin.floats = cameraRig->finalPosition.v;
    height.y = 0.0f;
    height.z = 0.75f;
    Math::Vector4f direction;
    PackedValue target;
    target.floats = _mm_add_ps(height.v, center.v);
    direction.v = DifferenceOfPackedPoints(target.doubles, origin.doubles);
    direction.v = *(__m128*)Vector3::Normalized((Vector3*)&height, (Vector3*)&direction);

    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(*(Vector3*)&direction),
                                                Vector3::Elevation((Vector3*)&direction), 0.0f);
    cameraRig->SetOrientation(&q, 0.0f, false);
}
