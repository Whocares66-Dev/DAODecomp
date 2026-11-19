// Candidate for 0x0069EBB0 CCCreature::SetControllerInteractionCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0x778 / 4];           // 0x000 - 0x777
    int controllerInteractionCount; // 0x778
    void SetControllerInteractionCount(unsigned char count);
    void ApplyControllerInteraction(unsigned char count);
};

// FUNCTION: 0x0069EBB0
void CCCreature::SetControllerInteractionCount(unsigned char count)
{
    controllerInteractionCount = count;
    ApplyControllerInteraction(count);
}
