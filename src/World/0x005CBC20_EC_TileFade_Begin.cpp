// Candidate for 0x005CBC20 EC::TileFade::Begin

namespace EC {
class TileFade {
public:
    static int s_activeCount;
    float Begin();
    bool active;
};
}

// FUNCTION: 0x005CBC20
float EC::TileFade::Begin()
{
    static const float s_fadeSeconds = 0.1f;
    float result = s_fadeSeconds;
    if (!active) {
        active = true;
        ++s_activeCount;
        if (s_activeCount > 5) {
            result = 0.0001f;
        }
    }
    return result;
}
