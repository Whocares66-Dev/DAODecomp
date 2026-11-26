#pragma once
// Math::SineFade: the 0x20-byte eased value CClientExoApp keeps as its time scale (+0x2BC). The constructor
// (inlined in CClientExoApp's, 0x005DC7D9..0x005DC809) zeroes duration, saved, elapsed, fraction and clears active;
// Advance 0x005CC4D0 is called once per frame by FrameUpdate with the frame step, SetTimeScale 0x005D81C0 starts a fade.
namespace Math {
struct SineEase {
    float operator()(const float& from, const float& to, float t);  // 0x005CBC90
};

struct SineFade {
    float from, to, duration, current, saved, elapsed, fraction;
    bool active;
    SineEase ease;
    __forceinline SineFade() { fraction = 0.0f; elapsed = 0.0f; duration = 0.0f; saved = 0.0f; active = false; }
    void Advance(float step);
};
}
