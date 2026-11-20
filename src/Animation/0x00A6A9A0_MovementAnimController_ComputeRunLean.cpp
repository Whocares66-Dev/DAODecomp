// Candidate for 0x00A6A9A0 MovementAnimController::ComputeRunLean.

namespace std { class wstring; }

class AnimBase {
public:
    bool HasAnimationById(unsigned int animId, void* treeName);
};

class LeanController {
public:
    char pad0[0x20];
    float leanValue;
    float Update(unsigned int dtMs, void* heading);
    float Decay(unsigned int dtMs);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    LeanController* lean;
    char pad1[0x40 - 0x18];
    unsigned int moveFlags;
    char pad2[0x6C - 0x44];
    bool combat;
    char pad3[0x178 - 0x6D];
    std::wstring* currentTreeName;

    bool IsRunSpeed(float speed) const;
    float ComputeRunLean(int dtMs, void* heading, float speed);
};

// FUNCTION: 0x00A6A9A0
float MovementAnimController::ComputeRunLean(int dtMs, void* heading, float speed)
{
    float result = 0.0f;
    if (lean != 0 && !combat && animBase->HasAnimationById(0x42, currentTreeName)) {
        std::wstring* tree = currentTreeName;
        AnimBase* animation = animBase;
        if (animation->HasAnimationById(0x41, tree) && IsRunSpeed(speed)) {
            unsigned int flags = moveFlags;
            bool bit4 = ((flags >> 4) & 1) != 0;
            bool bit5 = ((flags >> 5) & 1) != 0;
            if (!bit4 && !bit5) {
                result = lean->Update(dtMs, heading);
                if (result == 0.0f && lean->leanValue != 0.0f) {
                    result = lean->Decay(dtMs);
                }
            }
        }
    }
    return result;
}

