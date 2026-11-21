#include <math.h>
__forceinline float RoundFloat(volatile float x) { return x; }

namespace EC {
namespace Cutscene {
class CutscenePlayer {
public:
    char pad0[0x11e];
    bool field_0x11e;
};

class Actor {
public:
    void* GetLookAt();
    void GetModelPlacement(float* position, float* rotation, float* third, bool resetFirst);
    void RealignOrientation(float time);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
    char pad1[0x15e - 0x154];
    bool realignWanted;
    bool realignSkipsToleranceTest;
    bool realigned;
    bool realignForced;
    bool movedThisStep;
    char pad2;
    float unk164;
};
}
}

class LookAt {
public:
    void SetEyePlacement(void* eyePosition, void* rotation, void* offset);
    char pad0[0x110];
    float eyeOffsetRotation[4];
};

namespace Math {
class VectorUA4f {
public:
    static float __cdecl Dot4(float* a, float* b);
};
}



__declspec(align(16)) struct RealignPose {
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

// FUNCTION: 0x007D0850
void EC::Cutscene::Actor::RealignOrientation(float time)
{
    static float s_toleranceDegrees;
    LookAt* lookAt = (LookAt*)GetLookAt();
    if (lookAt == 0) {
        return;
    }
    bool bVar1 = false;
    bool local4c = false;
    if (realignForced || (time >= unk164 && player->field_0x11e)) {
        bVar1 = true;
        local4c = true;
        unk164 = (float)(unk164 + 1.0);
    }
    if (movedThisStep && !bVar1) {
        realignWanted = false;
    }
    RealignPose p;
    p.f8 = 0.0f;
    p.f9 = 0.0f;
    p.f10 = 0.0f;
    p.f0 = 0.0f;
    p.f1 = 0.0f;
    p.f2 = 0.0f;
    p.f3 = 1.0f;
    p.f7 = 1.0f;
    float* third = realignWanted ? &p.f4 : 0;
    p.f4 = 0.0f;
    p.f5 = 0.0f;
    p.f6 = 0.0f;
    GetModelPlacement(&p.f8, &p.f0, third, local4c);
    if (third != 0) {
        if (!realignSkipsToleranceTest && !realigned) {
            float d = Math::VectorUA4f::Dot4(third, lookAt->eyeOffsetRotation);
            double absd = RoundFloat((float)fabs(d));
            float half = (float)(s_toleranceDegrees * 0.017453279346227646 * 0.5);
            float c = (float)cos((double)half);
            if ((double)c < absd) {
                third = 0;
            }
        }
    }
    realigned = third != 0;
    lookAt->SetEyePlacement(&p.f8, &p.f0, third);
}


