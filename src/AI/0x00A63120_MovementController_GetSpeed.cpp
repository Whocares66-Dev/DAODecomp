class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};

extern CRules* g_rules;

class MovementController {
public:
    char pad0[0xd4];
    float speedMultiplier;
    char pad1[4];
    float speedOffset;
    char pad2[0xec - 0xe0];
    unsigned short appearanceType;
    char pad3[0xf0 - 0xee];
    int state;
    char pad4[0xf8 - 0xf4];
    bool hasMoveTarget;
    bool combatSpeed;
    float GetSpeed();
};

// FUNCTION: 0x00A63120
float MovementController::GetSpeed()
{
    float speed = 5.0f;
    int st = state;
    unsigned int column;
    if (combatSpeed) {
        column = (hasMoveTarget ? 0xf55474a2u : 0u) + 0xdc3ebb2u;
    } else if (st == 1) {
        column = 0x958f23c8u;
    } else {
        column = 0xa0dcd78cu;
    }
    switch (st) {
    case 0:
    case 3:
    case 4:
        speed = 0.0f;
        break;
    case 1:
    case 2:
        g_rules->GetFloat(2, appearanceType, column, &speed);
        speed = speedOffset + speed;
        break;
    }
    return speedMultiplier * speed;
}
