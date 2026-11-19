// Candidate for 0x006CAB40 LookAt::ResetToNeutralNoRestart.

struct LookAt {
    char pad0[0x24];
    float partTimerA;
    char pad1[0x68 - 0x28];
    float partTimerB;
    char pad2[0xac - 0x6c];
    float partTimerC;
    char pad3[0xdc - 0xb0];
    int state;
    char pad4[0x144 - 0xe0];
    unsigned char dirty;

    void Apply(float weight, int flags);
    void ResetToNeutralNoRestart();
};

// FUNCTION: 0x006CAB40
void LookAt::ResetToNeutralNoRestart()
{
    if (state != 0) {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, 0);
    state = 0;
    partTimerA = -1.0f;
    partTimerB = -1.0f;
    partTimerC = -1.0f;
}
