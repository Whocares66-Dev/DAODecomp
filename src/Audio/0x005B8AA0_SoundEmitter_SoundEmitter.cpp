#include <xmmintrin.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count = 0);
    ~vector();
};
}

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
    Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
};
}

class SoundEmitter {
public:
    SoundEmitter();
    std::wstring reverbPreset;
    unsigned char registered;
    unsigned char dirty;
    std::vector<int*> instances;
    Math::Vector4f position;
    Math::Vector4f direction;
    Math::Vector4f velocity;
};

// FUNCTION: 0x005B8AA0
SoundEmitter::SoundEmitter()
{
    registered = 0;
    dirty = 1;
    Math::Vector4f d(0.0f, -1.0f, 0.0f);
    *(__m128*)&direction = *(__m128*)&d;
}
