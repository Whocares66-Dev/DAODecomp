// Candidate for 0x00763C90 PlayerSteering::StopIfNoInput.

class CreatureStandIn {
public:
    int pad0[0xb24 / 4];
    bool driven;
};

class PlayerSteering {
public:
    CreatureStandIn* creature;
    int pad4[(0x10 - 4) / 4];
    float dirX;
    float dirY;
    float dirZ;
    float dirW;

    void StopMoving();
    void StopIfNoInput();
};

// FUNCTION: 0x00763C90
void PlayerSteering::StopIfNoInput()
{
    if (creature->driven == true && dirX == 0.0f && dirY == 0.0f && dirZ == 0.0f) {
        StopMoving();
        return;
    }
    return;
}
