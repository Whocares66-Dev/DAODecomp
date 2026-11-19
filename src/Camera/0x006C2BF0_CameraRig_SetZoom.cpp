// Candidate for 0x006C2BF0 CameraRig::SetZoom. Check: python tools/daocheck.py <this file>

class CameraBehaviour {
public:
    char pad0[0x88];
    float unk88;
};

class CameraRig {
public:
    char pad0[0x24];
    float zoom;
    CameraBehaviour* FindBehaviour(int a, int b);
    void SetZoom(float value);
};

// FUNCTION: 0x006C2BF0
void CameraRig::SetZoom(float value)
{
    CameraBehaviour* behaviour = FindBehaviour(2, 0);
    if (behaviour != 0) {
        behaviour->unk88 = value;
        return;
    }
    zoom = value;
}
