#include "EC/Cutscene/Actor/ActionShake.h"
#include "Conversation.h"
#include "Quaternion.h"
#include <xmmintrin.h>

static __forceinline void AddOffset(Math::Vector4f* dst, __m128 deltaVal)
{
    dst->v = _mm_add_ps(deltaVal, dst->v);
}

static __forceinline void Sample(Math::Vector4f& delta, float* const& yaw, float* const& pitch, float* const& roll, int idx)
{
    delta.x = yaw[idx];
    delta.y = pitch[idx];
    delta.z = roll[idx];
}

// FUNCTION: 0x007D0ED0
void EC::Cutscene::Actor::ActionShake::Update(float dt, float tLocal)
{
    float span = stop - start;
    if (tLocal <= span) {
        if (shakeType == 1 || shakeType == 2) {
            Math::Vector4f delta;
            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
            if (noiseTables.size() >= 3) {
                int idx = (int)(tLocal / 0.009999999776482582);
                Sample(delta, noiseTables[0], noiseTables[1], noiseTables[2], idx);
                Quaternion t1;
                Quaternion t2;
                Quaternion t3;
                if (shakeType == 1) {
                    actor->SetStageLocalOrientation(
                        *Quaternion::Multiply(
                            &t3,
                            *(Quaternion*)actor->GetStageLocalOrientation((float*)&t2),
                            *Quaternion::FromYawPitchRoll(&t1, delta.x, delta.y, delta.z)),
                        0);
                    EC::Cutscene::Actor* a = actor;
                    CutscenePlayer* pl = a->player;
                    Conversation* conv = pl->conversation;
                    if (conv != 0 && pl->cameraActor == a) {
                        AddOffset((Math::Vector4f*)&conv->cameraTurnOffset, delta.v);
                    }
                } else if (shakeType == 2) {
                    Math::Vector4f* pos = (Math::Vector4f*)actor->GetStageLocalPosition((float*)&t3);
                    *(__m128*)&t1 = _mm_add_ps(pos->v, delta.v);
                    actor->SetStagePlace((const Math::Vector4f*)&t1, 0);
                }
            }
        }
    }
}
