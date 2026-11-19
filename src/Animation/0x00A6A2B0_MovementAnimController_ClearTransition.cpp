// Candidate for 0x00A6A2B0 MovementAnimController::ClearTransition.

class RootMotion {
public:
    char pad0[0x40];
    void Reset();
};

struct TransitionState {
    char pad0[0xc];
    unsigned int id;
};

class AnimBase {
public:
    char pad0[0x80];
    RootMotion root;
    TransitionState* transition;
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x50 - 0x14];
    float blend;
    char pad2[0x5c - 0x54];
    unsigned int transitionClip;
    void ClearTransition();
};

// FUNCTION: 0x00A6A2B0
void MovementAnimController::ClearTransition()
{
    if (transitionClip != 0) {
        TransitionState* t = animBase->transition;
        if (t != 0 && t->id == transitionClip) {
            animBase->root.Reset();
        }
        animBase->SetWeightById(transitionClip, 0.0f, blend, 0);
        transitionClip = 0;
    }
}
