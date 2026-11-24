// Candidate for 0x006C4C60 CameraRig::Update.
#include "CameraRigShake.h"
#include "CameraRigBehaviour.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray;
template<> class ECDynArray<unsigned int> {
public:
    int pad0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    void RemoveAt(unsigned int index);
};
}
#include "ChunkPool.h"  // verified class header (tools/adopt.py)

extern const float s_maxStep;
extern const double s_substepSeconds;
extern const double s_negativeSubstepSeconds;
extern const float s_substepSecondsFloat;


class ScalarBlend;
class PositionBlend;
class RotationBlendSource;

struct RigVec4 {
    float x,y,z,w;
    __forceinline RigVec4() {}
    __forceinline RigVec4(const RigVec4& p) { _mm_store_ps(&x,_mm_load_ps(&p.x)); }
    __forceinline RigVec4& operator=(const RigVec4& p) { _mm_store_ps(&x,_mm_load_ps(&p.x)); return *this; }
};

class CameraRig {
public:
    char pad0[0x30];
    int collisionMode;
    float pullIn;
    char pad1[0x0c];
    float yawRate;
    float pitchRate;
    char pad2[0x70 - 0x4c];
    __declspec(align(16)) RigVec4 finalPosition;
    __declspec(align(16)) RigVec4 rawPosition;
    char pad3[0xbc - 0x90];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;
    char pad4[0x114 - 0x110];
    CameraRigShake* shake;

    bool UpdateScalarBlend(float dt, ScalarBlend* b);
    bool UpdatePositionBlend(float dt, PositionBlend* b);
    bool UpdateRotationBlend(float dt, RotationBlendSource* b);
    bool UpdateOrbit(float dt, void* b);
    bool UpdateLookAt(float dt, void* b);
    bool UpdateCutsceneCamera(float dt, void* b);
    void UpdateTacticalCollision();
    void* GetOrbitDirection(void* out);
    void ReleasePullIn(float dt);
    void UpdatePullIn(float dt);
    void FadeNearbyObjects(float dt);
    void Update(float dtSeconds);
};

template<class T> __forceinline unsigned ArraySize(const ECBase::ECDynArray<T>& a) {
    unsigned n = 0;
    if (a.RawFirst()) n = (unsigned)(a.RawLast() - a.RawFirst());
    return n;
}
template<class T> __forceinline T& ArrayAt(ECBase::ECDynArray<T>& a, unsigned i) {
    if (i < ArraySize(a)) {
        if (!(i < ArraySize(a))) _invalid_parameter_noinfo();
        return a.RawFirst()[i];
    }
    return *(T*)&DAT_00c33ae4;
}

__forceinline void UpdateBehaviour(CameraRig* rig, float stepSeconds, unsigned& index, volatile bool& completed) {
                CameraRigBehaviour* record = ArrayAt(rig->behaviours, index);
                unsigned kind = record->kind;
                CameraRigBehaviour* behaviour = record;
                switch (kind) {
                case 0:
                    completed = rig->UpdatePositionBlend(stepSeconds, (PositionBlend*)behaviour);
                    break;
                case 1:
                    completed = rig->UpdateRotationBlend(stepSeconds, (RotationBlendSource*)behaviour);
                    break;
                case 2:
                    completed = rig->UpdateOrbit(stepSeconds, behaviour);
                    break;
                case 3:
                    completed = rig->UpdateLookAt(stepSeconds, behaviour);
                    break;
                case 4:
                    completed = rig->UpdateCutsceneCamera(stepSeconds, behaviour);
                    break;
                case 5:
                    completed = rig->UpdateScalarBlend(stepSeconds, (ScalarBlend*)behaviour);
                }
                if ((bool&)completed) {
                    rig->behaviourPool.Release((unsigned int*)&behaviour);
                    ((ECBase::ECDynArray<unsigned int>*)&rig->behaviours)->RemoveAt(index);
                    index = index - 1;
                }
}

__forceinline RigVec4 AddPositions(RigVec4 position, const RigVec4& offset) { __declspec(align(16)) RigVec4 r; _mm_store_ps(&r.x,_mm_add_ps(_mm_load_ps(&position.x),_mm_load_ps(&offset.x))); return r; }
// FUNCTION: 0x006C4C60
void CameraRig::Update(float dtSeconds)
{
    static float s_maxStep = 0.15f;
    if (!(dtSeconds < s_maxStep)) {
        dtSeconds = s_maxStep;
    }
    float dt = dtSeconds;
    double q = -0.014999999664723873;
    q = dt / q;
    *(__m128*)&rawPosition = *(__m128*)&finalPosition;
    volatile bool completed = false;
    int iVar4 = (int)q;
    float remainingSeconds = dtSeconds;
    if (0 < 1 - iVar4) {
        ECBase::ECDynArray<CameraRigBehaviour*>* list = &behaviours;
        int stepsLeft = 1 - iVar4;
        do {
            float stepSeconds;
            if (remainingSeconds < 0.014999999664723873) stepSeconds = remainingSeconds;
            else stepSeconds = 0.014999999664723873f;
            for (unsigned index = 0;
                 index < ArraySize(*list);
                 index = index + 1) {
                UpdateBehaviour(this, stepSeconds, index, completed);
            }
            stepsLeft = stepsLeft - 1;
            remainingSeconds = remainingSeconds - 0.014999999664723873;
        } while (stepsLeft != 0);
        dtSeconds = dtSeconds;
    }
    switch (collisionMode) {
    case 1:
        UpdatePullIn(dtSeconds);
    break;
    case 3:
        UpdateTacticalCollision();
        break;
    }
    float pull = pullIn;
    __declspec(align(16)) RigVec4 tmp;
    float* direction = (float*)GetOrbitDirection(&tmp);
    __declspec(align(16)) RigVec4 off;
    off.x = direction[0] * pull;
    off.y = direction[1] * pull;
    off.z = direction[2] * pull;
    finalPosition = AddPositions(rawPosition,off);
    FadeNearbyObjects(dtSeconds);
    ReleasePullIn(dtSeconds);
    yawRate = 0.0f;
    pitchRate = 0.0f;
    shake->Update(dtSeconds);
}
