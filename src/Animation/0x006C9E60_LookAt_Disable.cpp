// Candidate for 0x006C9E60 LookAt::Disable.

struct LookAt {
    char pad0[0xdc];
    int state;
    char pad1[0x144 - 0xe0];
    unsigned char dirty;

    void Disable();
};

// FUNCTION: 0x006C9E60
void LookAt::Disable()
{
    if (state != 0) {
        state = 2;
        dirty = 1;
    }
}
