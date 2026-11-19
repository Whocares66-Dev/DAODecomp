// Candidate for 0x006CAB90 LookAt::ResetToNeutral.

struct LookAt {
    char pad0[0x24];
    float eyesSpeed;
    char pad1[0x68 - 0x28];
    float headSpeed;
    char pad2[0xac - 0x6c];
    float bodySpeed;
    char pad3[0xdc - 0xb0];
    int state;
    char pad4[0x144 - 0xe0];
    unsigned char dirty;

    void Apply(float weight, int flags);
    void Enable();
    void ResetToNeutral();
};

// FUNCTION: 0x006CAB90
void LookAt::ResetToNeutral()
{
    int prev = state;
    if (prev != 0) {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, 0);
    eyesSpeed = -1.0f;
    state = 0;
    headSpeed = -1.0f;
    bodySpeed = -1.0f;
    if (prev == 1) {
        Enable();
    }
}
