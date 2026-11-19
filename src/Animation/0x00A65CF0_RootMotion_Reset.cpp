// Candidate for 0x00A65CF0 RootMotion::Reset.

class RootMotion {
public:
    void Reset();
private:
    char pad0[0x3c];
    int clipTimeMs;
    void* clip;
    char pad1[0x20];
    int endTimeMs;
    unsigned char hasTargetPosition;
    unsigned char hasTargetYaw;
    unsigned char runWithoutClip;
};

// FUNCTION: 0x00A65CF0
void RootMotion::Reset()
{
    if (clip != 0) {
        clipTimeMs = 0;
        clip = 0;
        endTimeMs = 0;
        hasTargetPosition = 0;
        hasTargetYaw = 0;
        runWithoutClip = 0;
    }
}
