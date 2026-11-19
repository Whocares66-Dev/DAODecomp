// Candidate for 0x006C9F80 LookAt::InitState. Check: python tools/daocheck.py <this file>

struct LookAt {
    char pad0[0x8];
    unsigned char followEyes;
    unsigned char followHead;
    unsigned char followBody;
    unsigned char shotFollowEyes;
    unsigned char shotFollowHead;
    unsigned char shotFollowBody;
    unsigned char shotLoaded;
    char pad1[0xdc - 0x0f];
    int state;
    char pad2[0x130 - 0xe0];
    unsigned char hasTarget;
    char pad3[0x144 - 0x131];
    unsigned char dirty;
    char pad4[0x148 - 0x145];
    int glanceCountdownMs;
    int targetSlots[4];
    char pad5[0x16c - 0x15c];
    unsigned char enabled;
    unsigned char keepEyeOffsetRotation;

    void InitState();
};

// FUNCTION: 0x006C9F80
void LookAt::InitState()
{
    unsigned char one = 1;
    followEyes = one;
    followHead = one;
    followBody = 0;
    shotFollowEyes = one;
    shotFollowHead = one;
    shotFollowBody = 0;
    shotLoaded = 0;
    state = 0;
    hasTarget = 0;
    keepEyeOffsetRotation = 0;
    glanceCountdownMs = 0;
    enabled = one;
    dirty = one;
    targetSlots[0] = -1;
    targetSlots[1] = -1;
    targetSlots[2] = -1;
    targetSlots[3] = -1;
}
