// Candidate for 0x005B6240 SoundDuck::OnStart.

class SoundDuck {
public:
    char pad0[0x34];
    float time;
    char pad1[0x08];
    int state;
    unsigned char eventStopped;
    void OnStart();
};

// FUNCTION: 0x005B6240
void SoundDuck::OnStart()
{
    int s = state;
    eventStopped = 0;
    if (s != 1) {
        time = 0.0f;
    }
    if (s == 3 || s == 0 || s == 4) {
        state = 1;
    }
}
