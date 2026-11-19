// Candidate for 0x006CAB00 LookAt::Enable.

struct LookAt {
    char pad0[0x24];
    float partTimerA;
    char pad1[0x68 - 0x28];
    float partTimerB;
    char pad2[0xAC - 0x6C];
    float partTimerC;
    char pad3[0xDC - 0xB0];
    int state;
    char pad4[0x144 - 0xE0];
    unsigned char dirty;

    void Apply(float weight, int flags);
    void Enable();
};

// FUNCTION: 0x006CAB00
void LookAt::Enable()
{
    if (state != 1) {
        state = 1;
        dirty = 1;
        Apply(0.0f, 0);
        partTimerA = -1.0f;
        partTimerB = -1.0f;
        partTimerC = -1.0f;
    }
}
