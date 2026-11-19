// Candidate for 0x00A636B0 MovementController::StopClipTravelLeft.

struct Vector3 {
    float x;
    float y;
    float z;
};

class AnimClip {
public:
    char pad0[0x20];
    Vector3 endTranslation;
    bool GetGobTranslation(int timeMs, Vector3* out);
};

namespace Math {
    struct Vector4f {
        static float Distance(void* a, void* b);
    };
}

class AnimBase {
public:
    char pad0[0xbc];
    int rootMotionTimeMs;
    AnimClip* rootMotionClip;
    AnimClip* GetNodeById(int id);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    int GetTransitionClipId(char param_1);
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad2[0xe0 - 0x75];
    float speed;
    char pad3[0xf0 - 0xe4];
    int state;
    float StopClipTravelLeft();
};

// FUNCTION: 0x00A636B0
float MovementController::StopClipTravelLeft()
{
    float result = 0.0f;
    if (visible && speed > result) {
        MovementAnimController* anim = animationController;
        AnimBase* base = anim->animBase;
        if (base != 0) {
            int timeMs = 0;
            int id = anim->GetTransitionClipId(0);
            AnimClip* clip = 0;
            if (id != 0) {
                clip = base->GetNodeById(id);
            } else if (state == 3) {
                clip = base->rootMotionClip;
                timeMs = base->rootMotionTimeMs;
            }
            if (clip != 0) {
                __declspec(align(16)) Vector3 v = { 0.0f, 0.0f, 0.0f };
                if (clip->GetGobTranslation(timeMs, &v)) {
                    result = Math::Vector4f::Distance(&v, &clip->endTranslation);
                }
            }
        }
    }
    return result;
}
