// Candidate for 0x0069EBD0 CCCreature::RefreshControllerInteraction.

class CCCreature {
public:
    int pad0[0x778 / 4];
    int controllerInteractionCount;   // 0x778
    void ApplyControllerInteraction(bool enable);
    void RefreshControllerInteraction();
};

// FUNCTION: 0x0069EBD0
void CCCreature::RefreshControllerInteraction()
{
    ApplyControllerInteraction(controllerInteractionCount > 0);
}
