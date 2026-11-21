namespace Animation {
extern unsigned int g_randomWaveSeed;

template<class T>
class RandomWaveController {
public:
    void Update(double delta);
    int pad0;
    T* target;
    T base;
    T variation;
    T period;
    T periodDelta;
    T fromValue;
    T toValue;
    double length;
    double time;
};
}

// FUNCTION: 0x008156E0
template<class T>
void Animation::RandomWaveController<T>::Update(double delta)
{
    this->time = delta + this->time;
    if (this->time > this->length) {
        unsigned int a = Animation::g_randomWaveSeed * 0x343fd + 0x269ec3;
        this->time = 0.0;
        int r1 = (a >> 16) & 0x7fff;
        a = a * 0x343fd + 0x269ec3;
        Animation::g_randomWaveSeed = a;
        int r2 = (a >> 16) & 0x7fff;
        float f1 = (float)((double)r1 * 6.103701889514923e-05 - 1.0);
        this->length = f1 * this->periodDelta + this->period;
        this->fromValue = this->toValue;
        float g = (float)(6.103701889514923e-05 * (float)r2 - 1.0);
        this->toValue = this->variation * this->base * g + this->base;
        *this->target = this->fromValue;
        return;
    }
    float f = (float)(this->time / this->length);
    f = (f > 1.0f && f < 0.0f) ? f : 0.0f;
    float s = f * f * (3.0 - 2.0 * f);
    float v = (1.0 - s) * this->fromValue + this->toValue * s;
    *this->target = v;
}

template class Animation::RandomWaveController<float>;
