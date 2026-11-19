class CameraBehaviour {
public:
    char pad0[0x38];
    float pullInReleaseSpeed;
};

class CameraRig {
public:
    char pad0[0x20];
    float measuredPitch;
    char pad1[0x50 - 0x24];
    float pitchKept;
    CameraBehaviour* FindBehaviour(int a, int b);
    void SetPitch(float pitch);
};

// FUNCTION: 0x006C2BC0
void CameraRig::SetPitch(float pitch)
{
    CameraBehaviour* b = FindBehaviour(2, 0);
    if (b != 0) {
        b->pullInReleaseSpeed = pitch;
    }
    measuredPitch = pitch;
    pitchKept = pitch;
}
