namespace Core {
template <class T>
class VectorUInt {
public:
    bool VectorContains(T* value);
};
}

namespace Math {
struct SineFade {
    float start;
    float target;
    float duration;
    float current;
    float unk10;
    float elapsed;
    float unk18;
    unsigned char active;
    unsigned char pad1d[3];
};
}

class CClientExoApp {
public:
    char pad0[0x2bc];
    Math::SineFade timeScale;
    Core::VectorUInt<unsigned int> timeScaleHolds;

    void SetTimeScale(float target, float duration, unsigned int id);
};

// FUNCTION: 0x005D81C0
void CClientExoApp::SetTimeScale(float target, float duration, unsigned int id)
{
    if (id != 0xffffffff && !timeScaleHolds.VectorContains(&id)) {
        return;
    }
    timeScale.start = timeScale.current;
    timeScale.target = target;
    timeScale.duration = duration;
    timeScale.elapsed = 0.0f;
    if (duration > 0.0f) {
        double c = timeScale.current;
        *(volatile unsigned char*)&timeScale.active = 1;
        timeScale.current = (float)c;
        return;
    }
    timeScale.current = target;
    timeScale.active = 0;
}
