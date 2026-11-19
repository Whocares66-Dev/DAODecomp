class CCCreature {
public:
    int pad0[0x778 / 4];
    int controllerInteractionCount;
    void ApplyControllerInteraction(bool enable);
    void AdjustControllerInteractionCount(bool param);
};

// FUNCTION: 0x006A0E30
void CCCreature::AdjustControllerInteractionCount(bool param)
{
    int count = controllerInteractionCount;
    bool wasPositive = count > 0;
    int step = param ? 1 : -1;
    count += step;
    controllerInteractionCount = count;
    bool isPositive = count > 0;
    param = isPositive;
    if (wasPositive != isPositive)
    {
        ApplyControllerInteraction(param);
    }
}
