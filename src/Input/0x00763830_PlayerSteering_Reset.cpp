// Candidate for 0x00763830 PlayerSteering::Reset. Check: python tools/daocheck.py <this file>

class CreatureStandIn {
public:
    int pad0[0xb24 / 4];
    bool driven;
};

class PlayerSteering {
public:
    CreatureStandIn* creature;
    int pad4[(0x3c - 4) / 4];
    unsigned char unk3C;

    void StopMoving();
    void Reset();
};

// FUNCTION: 0x00763830
void PlayerSteering::Reset()
{
    unk3C = 0;
    if (creature->driven == true) {
        StopMoving();
        return;
    }
    return;
}
