class MovementController {
public:
    int pad0[0xf0 / 4];
    int state;

    void SetState(int state);
};

class CreatureStandIn {
public:
    int pad0[0xa30 / 4];
    MovementController movementController;
};

class PlayerSteering {
public:
    CreatureStandIn* creature;
    int pad4[(0x3c - 4) / 4];
    unsigned char unk3C;

    void StopMoving();
    void Reset();
};

// FUNCTION: 0x00763810
void PlayerSteering::StopMoving()
{
    MovementController* mc = &creature->movementController;
    int s = mc->state;
    if (s != 0 && s != 3) {
        mc->SetState(3);
    }
}
