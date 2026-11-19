class AnimBase {
public:
    char pad0[0x10];
    unsigned char flags;
    void* sceneInstance;
    void* modelLods;
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
    void SetCurrentAnimationByName(void* name, float speed, float blend, float startOffset, void* treeName, bool startRootMotion);
};

// FUNCTION: 0x00A60220
void AnimBase::SetCurrentAnimationByName(void* name, float speed, float blend, float startOffset, void* treeName, bool startRootMotion)
{
    SetCurrentAnimation(0, speed, blend, startOffset, name, treeName, startRootMotion);
}
