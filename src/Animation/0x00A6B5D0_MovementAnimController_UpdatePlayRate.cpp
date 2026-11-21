#include <math.h>
// Candidate for 0x00A6B5D0 MovementAnimController::UpdatePlayRate.

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void unk70();
    virtual void SetSpeed(const void* name, float rate, int flag);
};

namespace ECBase {
class ECString { public: int pad[7]; };
template<class T> class ECDynArray {
public:
    int pad0;
    T* volatile first;
    T* last;
    int size() const { T* f = first; if (f == 0) return 0; return (int)(last - f); }
    T* at(unsigned i) { T* f = first; if (f == 0 || i >= (unsigned)((last - f))) return &s_default; return first + i; }
    static T s_default;
};
}

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    int pad14[3]; float animSpeeds[4]; float gameSpeeds[3]; int pad3C[3]; float playRateMultiplier; int pad4C[7];
    float appliedPlayRate;
    bool combat;
    bool leafClipsRunning; bool locked; bool strafing; char pad2[0x134 - 0x70];
    float speed;

    static ECBase::ECDynArray<ECBase::ECString> s_leafNamesCombat;
    static ECBase::ECDynArray<ECBase::ECString> s_leafNamesNonCombat;
    float ComputePlayRate(float s);
    void UpdatePlayRate();
};

__declspec(noinline) float MovementAnimController::ComputePlayRate(float speed)
{
    float fVar1;
    float fVar2;
    float local_8;
    float local_4;
    float ratio;
    if (combat) {
        if (strafing) {
            fVar1 = animSpeeds[2];
        } else {
            fVar1 = animSpeeds[3];
        }
        local_8 = fVar1;
        fVar2 = gameSpeeds[2];
        local_4 = fVar2;
    } else {
        local_8 = animSpeeds[0];
        fVar1 = animSpeeds[1];
        local_4 = gameSpeeds[0];
        fVar2 = gameSpeeds[1];
    }
    float r1 = speed / fVar1;
    ratio = r1;
    if (fabs(fVar2 - local_4) > 0.000001f) {
        if (fVar2 - 0.000001f < speed) {
            ratio = r1;
        } else if (speed < local_4 - 0.000001f) {
            ratio = speed / local_8;
        } else {
            float ll = local_4 / local_8;
            float q = fVar2 / fVar1;
            float t = (speed - local_4) / (fVar2 - local_4);
            ratio = ll + t * (q - ll);
        }
    }
    float result = playRateMultiplier * ratio;
    return result;
}

// FUNCTION: 0x00A6B5D0
void MovementAnimController::UpdatePlayRate()
{
    float rate = ComputePlayRate(speed);
    if (rate >= 0.0f && rate != appliedPlayRate) {
        appliedPlayRate = rate;
        ECBase::ECDynArray<ECBase::ECString>* arr = &s_leafNamesCombat;
        if (!combat) {
            arr = &s_leafNamesNonCombat;
        }
        unsigned count = arr->size();
        for (unsigned i = 0; i < count; ++i) {
            const ECBase::ECString* name = arr->at(i);
            AnimBase* __restrict ab = animBase;
            ab->SetSpeed(name, ((volatile float&)rate), 0);
        }
    }
}

