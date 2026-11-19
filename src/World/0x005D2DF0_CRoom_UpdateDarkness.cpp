// Candidate for 0x005D2DF0 CRoom::UpdateDarkness.

namespace Math {
class SineFade {
public:
    void Advance(float dt);
    int pad0[3];
    float current;     // +0xC
    int pad1[4];
};
}

class CRoom {
public:
    virtual ~CRoom() {}
    void UpdateDarkness(float seconds);
    void ApplyDarknessLevel(float level);
    int pad0[0x264 / 4 - 1];   // +0x04 .. +0x263
    int loadState;             // +0x264
    int pad1[(0x2F4 - 0x268) / 4];
    unsigned char fadeEnabled; // +0x2F4
    unsigned char pad2b[3];
    int pad2[(0x328 - 0x2F8) / 4];
    Math::SineFade darknessFade; // +0x328
    int pad3[(0x36C - 0x348) / 4];
    float appliedDarkness;     // +0x36C
};

// FUNCTION: 0x005D2DF0
void CRoom::UpdateDarkness(float seconds)
{
    if (loadState == 1) {
        darknessFade.Advance(seconds);
        seconds = darknessFade.current;
        if (fadeEnabled == 0) {
            seconds = 0.0f;
        }
        if (seconds != appliedDarkness) {
            appliedDarkness = seconds;
            ApplyDarknessLevel(seconds);
        }
    }
}
