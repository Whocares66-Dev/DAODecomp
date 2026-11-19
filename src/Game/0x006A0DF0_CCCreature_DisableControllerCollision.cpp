class CCCreature;

class CCCreatureController {
public:
    int pad0[0xE8 / 4];
    unsigned short pad1;               // 0xE8
    unsigned char collisionDisabled;   // 0xEA
};

class CCCreature {
public:
    int pad0[0x154 / 4];
    CCCreatureController* controller;  // 0x154
    int pad1[(0x420 - 0x158) / 4];
    unsigned char controllerCollisionOff;  // 0x420
    void SetControllerInteractionCount(unsigned char count);
    void DisableControllerCollision();
};

// FUNCTION: 0x006A0DF0
void CCCreature::DisableControllerCollision()
{
    controller->collisionDisabled = 1;
    SetControllerInteractionCount(0);
    controllerCollisionOff = 1;
}
