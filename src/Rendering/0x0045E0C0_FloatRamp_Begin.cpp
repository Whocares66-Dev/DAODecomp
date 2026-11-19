// Candidate for 0x0045E0C0 FloatRamp::Begin.

class FloatRamp {
public:
    float from;
    float to;
    float duration;
    float current;
    char pad10[4];
    float elapsed;
    char pad18[4];
    unsigned char active;
    void Begin(float* from, float* to, float duration);
};

// FUNCTION: 0x0045E0C0
void FloatRamp::Begin(float* from, float* to, float duration)
{
    this->from = *from;
    this->to = *to;
    this->duration = duration;
    float zero = 0.0f;
    this->elapsed = zero;
    if (duration > zero) {
        this->current = *from;
        this->active = 1;
        return;
    }
    this->current = *to;
    this->active = 0;
}
