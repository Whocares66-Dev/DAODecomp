// Candidate for 0x00A69DF0 MovementAnimController::DeactivateWhenFaded.

class AnimBase {
public:
    float GetWeight(void* name, void* treeName);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x70 - 0x14];
    bool active;
    char pad2[0x178 - 0x71];
    void* currentTreeName;
    void ZeroTreeWeights();
    void StopLeafClips();
    void DeactivateWhenFaded();
};

// FUNCTION: 0x00A69DF0
void MovementAnimController::DeactivateWhenFaded()
{
    float w = animBase->GetWeight(currentTreeName, 0);
    if (w < 0.000000999999997475242708f) {
        ZeroTreeWeights();
        StopLeafClips();
        active = false;
    }
}
