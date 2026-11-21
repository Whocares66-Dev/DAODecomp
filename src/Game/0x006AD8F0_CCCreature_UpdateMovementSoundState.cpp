extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
// Candidate for 0x006AD8F0 CCCreature::UpdateMovementSoundState.

class CCCreature {
public:
    char pad0[0x954];
    float unk954;                 // 0x954
    unsigned char unk958;         // 0x958
    char pad1[0xB20 - 0x959];
    int movementState;            // 0xB20

    void UpdateSoundEmitters(float elapsed);
    void UpdateMovementSoundState(float dt);
};

// FUNCTION: 0x006AD8F0
void CCCreature::UpdateMovementSoundState(float dt)
{
    UpdateSoundEmitters(dt);
    int state = movementState;
    unk958 = (unsigned char)state;
    switch ((unsigned char)state)
    {
    case 1:
    case 4:
        {
            dt = unk954 - dt;
            unk954 = dt;
            if (dt < 0.0f)
                unk954 = 0.0f;
            return;
        }
    case 0:
    case 3:
        unk954 = 0.0f;
        return;
    case 2:
        {
            // Keep the elapsed value in x87 before reading the current level.
            double delta = *(volatile float*)&dt;
            _ReadBarrier();
            dt = (float)(delta + unk954);
            unk954 = dt;
            if (dt > 1.0f)
                unk954 = 1.0f;
            return;
        }
    default:
        return;
    }
}
