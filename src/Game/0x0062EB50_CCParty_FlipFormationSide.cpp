class CCParty {
public:
    int pad0[0x224 / 4];
    float followAccumulator;
    float sideFlipTimer;
    int pad1[0x224 / 4];
    unsigned char formationSide;
    void FlipFormationSide();
};

// FUNCTION: 0x0062EB50
void CCParty::FlipFormationSide()
{
    static float s_formationFlipMinSeconds = 0.26f;
    if (this->sideFlipTimer > s_formationFlipMinSeconds) {
        this->followAccumulator = -0.5f;
        this->sideFlipTimer = 0.0f;
        this->formationSide = (this->formationSide == 0);
    }
}
