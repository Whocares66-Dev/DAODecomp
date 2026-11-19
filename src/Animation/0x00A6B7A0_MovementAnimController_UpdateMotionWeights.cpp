#include <math.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
    virtual void unk80(); virtual void unk84();
    virtual void SetWeight(const std::wstring& name, float weight, float blend, int zero);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x40 - 0x14];
    unsigned int moveFlags;
    char pad2[0x50 - 0x44];
    float blend;
    char pad3[0x6C - 0x54];
    bool combat;
    char pad4[0x110 - 0x6D];
    int input[9];
    float speed;

    static std::wstring s_nameWalkForward;
    static std::wstring s_nameWalkBackward;
    static std::wstring s_nameRunForward;
    static std::wstring s_paramWalk;
    static std::wstring s_paramRun;
    static std::wstring s_paramWalkBackward;
    static std::wstring s_paramWalkForward;

    void UpdatePlayRate();
    float ComputeRunLean(int dt, void* heading, float speed);
    float ComputeRunBlend(float speed);
    void SetRunLeanWeights(float lean, float blend);
    void UpdateMotionWeights(int dt);
};

// FUNCTION: 0x00A6B7A0
void MovementAnimController::UpdateMotionWeights(int dt)
{
    if (animBase != 0) {
        UpdatePlayRate();
        unsigned int flags = moveFlags;
        unsigned char shifted = (unsigned char)(flags >> 1);
        if ((shifted & 1) != 0) {
            animBase->SetWeight(s_nameWalkBackward, 1.0f, blend, 0);
        } else if ((flags & 1) != 0) {
            if (!combat) {
                float lean = 0.0f;
                if ((flags & 0xc) != 0) {
                    lean = ComputeRunLean(dt, input, speed);
                }
                float w = 1.0f - fabsf(lean);
                animBase->SetWeight(s_nameWalkForward, w, blend, 0);
                animBase->SetWeight(s_nameRunForward, w, blend, 0);
                SetRunLeanWeights(lean, blend);
            } else {
                animBase->SetWeight(s_nameRunForward, 1.0f, blend, 0);
            }
        }
        float rb = ComputeRunBlend(speed);
        animBase->SetWeight(s_paramWalk, 1.0f - rb, blend, 0);
        animBase->SetWeight(s_paramRun, rb, blend, 0);
        unsigned char s2 = (unsigned char)(moveFlags >> 1);
        if ((s2 & 1) != 0) {
            animBase->SetWeight(s_paramWalkBackward, 1.0f, blend, 0);
            animBase->SetWeight(s_paramWalkForward, 0.0f, blend, 0);
        } else {
            animBase->SetWeight(s_paramWalkForward, 1.0f, blend, 0);
            animBase->SetWeight(s_paramWalkBackward, 0.0f, blend, 0);
        }
        blend = 4.0f;
    }
}
