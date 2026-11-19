// Candidate for 0x0070AB20 GameModeExplore::AimRingEffect.

class GameModeExplore {
public:
    static int __stdcall AimRingEffect(int param_1, char param_2);
};

// FUNCTION: 0x0070AB20
int __stdcall GameModeExplore::AimRingEffect(int param_1, char param_2)
{
    switch (param_1) {
    case 1:
        return (param_2 != 0) * 2 + 0x7541;
    case 2:
        return 0x7542;
    default:
        return 0x7541;
    }
}
