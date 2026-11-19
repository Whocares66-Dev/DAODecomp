struct Vector3 {
    float x, y, z;
    static float Magnitude(const Vector3& v);
};

class AnimClip {
public:
    char pad0[0x20];
    Vector3 endTranslation;
    bool GetGobTranslation(int timeMs, Vector3* out);
};

class AnimBase {
public:
    char pad0[0xb4];
    float translationScale;
    AnimClip* GetNodeById(int id);
};

class LeanController {
public:
    void Reset();
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    LeanController* lean;
    char pad1[0x54 - 0x18];
    int mode;
    char pad2[0x5C - 0x58];
    int transitionClip;
    int nextStopClip;
    char pad3[0x6F - 0x64];
    bool strafing;
    static char s_startStopEnabled;
    char pad4[0x130 - 0x70];
    float remainingDistance;
    int GetTransitionClipId(char param_1);
    void PlayTransition(int clip, float rate);
    void EndTransition();
    void EnterStop();
};

// callee body (matched at 0x00A69BA0), kept noinline for register tracking
__declspec(noinline) int MovementAnimController::GetTransitionClipId(char param_1)
{
    int iVar1 = 0;
    if (s_startStopEnabled != 0 && !strafing) {
        if (param_1 != 0 || mode != 8 || (iVar1 = transitionClip, iVar1 == 0)) {
            iVar1 = nextStopClip;
        }
        if (iVar1 == 1) {
            iVar1 = 0;
        }
    }
    return iVar1;
}

// FUNCTION: 0x00A6AD50
void MovementAnimController::EnterStop()
{
    if (lean) {
        lean->Reset();
    }
    int clip = GetTransitionClipId(1);
    if (clip != 0) {
        float rate = 1.0f;
        if (remainingDistance >= 0.0f) {
            AnimClip* node = animBase->GetNodeById(clip);
            if (node) {
                __declspec(align(16)) Vector3 gob;
                gob.x = 0.0f;
                gob.y = 0.0f;
                gob.z = 0.0f;
                node->GetGobTranslation(0, &gob);
                float mag = Vector3::Magnitude(node->endTranslation);
                double r = remainingDistance / mag;
                if (r < 0.25) {
                    r = 0.25;
                }
                rate = (float)r;
            }
        }
        PlayTransition(clip, 1.0f);
        animBase->translationScale = rate;
        nextStopClip = 0;
        return;
    }
    EndTransition();
    nextStopClip = 0;
}
