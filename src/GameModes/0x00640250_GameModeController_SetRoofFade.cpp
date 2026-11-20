namespace Math {
struct SineFade {
    float start;
    float target;
    float duration;
    float current;
    float unk10;
    float elapsed;
    float unk18;
    bool active;
    char pad1D[3];

    void Start(const float& from, float to, float length) {
        start = from;
        target = to;
        duration = length;
        elapsed = 0.0f;
        if (length > 0.0f) {
            current = from;
            active = true;
        } else {
            active = false;
            current = target;
        }
    }
};
}

class GameModeController {
public:
    char pad0[0xb0];
    Math::SineFade roofFade;
    char padD0[4];
    bool roofFadeFlag;
    void SetRoofFade(bool on, float length, bool flag);
};

// FUNCTION: 0x00640250
void GameModeController::SetRoofFade(bool on, float length, bool flag) {
    if (on)
        roofFade.Start(roofFade.current, 0.0f, length);
    else
        roofFade.Start(roofFade.current, 1.0f, length);
    roofFadeFlag = flag;
}
