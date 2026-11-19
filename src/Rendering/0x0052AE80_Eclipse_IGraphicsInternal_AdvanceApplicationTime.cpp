namespace Eclipse {
class IGraphicsInternal {
public:
    void AdvanceApplicationTime(float dt);

    char pad0[0x3C];
    float frameSeconds;
    double applicationTime;
    char pad1[0xCA - 0x48];
    unsigned char applicationTimePaused;
};
}

// FUNCTION: 0x0052AE80
void Eclipse::IGraphicsInternal::AdvanceApplicationTime(float dt)
{
    frameSeconds = dt;
    if (applicationTimePaused == 0)
        applicationTime = applicationTime + dt;
}
