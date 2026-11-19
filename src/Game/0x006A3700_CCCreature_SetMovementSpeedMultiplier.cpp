// Candidate for 0x006A3700 CCCreature::SetMovementSpeedMultiplier. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0xA94 / 4];   // 0x000 - 0xA93
    float speedMultiplier; // 0xA94 (MovementController +0xD4)
    void SetMovementSpeedMultiplier(float value);
};

// FUNCTION: 0x006A3700
void CCCreature::SetMovementSpeedMultiplier(float value)
{
    speedMultiplier = value;
}
