class FloatRamp {
public:
    float from;
    float to;
    float duration;
    float current;
    char pad10[4];
    float elapsed;
    volatile float t;
    unsigned char active;
    void Advance(float dt);
};

// FUNCTION: 0x0045F080
void FloatRamp::Advance(float dt)
{
    float zero = 0.0f;
    if (duration > zero && elapsed < duration) {
        dt = elapsed + dt;
        elapsed = dt;
        if (duration < elapsed) {
            elapsed = duration;
        }
        dt = elapsed / duration;
        t = dt;
        if (dt >= 1.0f) {
            t = 1.0f;
            active = 0;
            current = (to - from) * t + from;
            return;
        }
        current = (to - from) * t + from;
    }
}
