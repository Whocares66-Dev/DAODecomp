class Behaviour {
public:
    int pad0[13];
    float pullIn;
};

class CameraRig {
public:
    int pad0[6];
    float measuredYaw;
    float yaw;
    Behaviour* FindBehaviour(int a, int b);
    void SetYaw(float value);
};

// FUNCTION: 0x006C2B90
void CameraRig::SetYaw(float value)
{
    Behaviour* b = FindBehaviour(2, 0);
    if (b != 0) {
        b->pullIn = value;
    }
    measuredYaw = value;
    yaw = value;
}
