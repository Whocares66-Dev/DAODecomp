class CGameEffect {
public:
    char pad0[0x24];
    int effectType;
    int durationType;
    int duration;
    int elapsed;
    int animation;
    int animationPriority;
    int GetAnimation();
    int GetAnimationPriority();
};

int CGameEffect::GetAnimation() { return animation; }

// FUNCTION: 0x00A65380
int CGameEffect::GetAnimationPriority()
{
    if (durationType == 6)
        return 999;
    if (GetAnimation() == 0 && effectType >= 12)
        return 0;
    return animationPriority;
}
