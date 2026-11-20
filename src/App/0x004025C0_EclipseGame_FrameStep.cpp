extern double DAT_00ADE210;
namespace Animation {
class AnimationManager {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void SetDouble(double v);
    static AnimationManager* Get();
};
}

class Disposable {
public:
    virtual void unk0();
    virtual float SetFloat(float v);
    virtual float GetFloat();
    virtual void unkC();
    virtual void unk10();
    virtual float GetFloat2();
};

class EclipseGame {
public:
    void FrameStep();
    char pad0[0xb4];
    Disposable* unkB4;
    char pad1[0xbc - 0xb8];
    float unkBC;
    char pad2[0x254 - 0xc0];
    float unk254;
};

// FUNCTION: 0x004025C0
void EclipseGame::FrameStep()
{
    static volatile float s_smoothedFps;
    unkB4->SetFloat(unk254);
    unkBC = unkB4->GetFloat();
    Animation::AnimationManager::Get()->SetDouble((double)unkB4->GetFloat2());
    if (!(unkBC > 0.0f))
        return;
    float s = s_smoothedFps;
    s = s + unkBC * (1.0f / unkBC - s);
    if ((double)s < DAT_00ADE210) {
        s_smoothedFps = 0.0f;
        return;
    }
    s_smoothedFps = s;
}

