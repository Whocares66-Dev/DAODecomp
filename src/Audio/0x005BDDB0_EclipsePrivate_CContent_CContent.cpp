#include <xmmintrin.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad0[7];
};
}

namespace Math {
union Vector4f {
    __m128 v;
    struct {
        float x, y, z, w;
    };
};
}

namespace EclipsePrivate {
class CContent {
public:
    virtual ~CContent();
    float directOcclusion;
    float reverbOcclusion;
    float panLevel;
    std::wstring eventPath;
    int pad1[2];
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    CContent();
};
}

// FUNCTION: 0x005BDDB0
EclipsePrivate::CContent::CContent()
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    panLevel = 0.0f;
    directOcclusion = 0.0f;
    reverbOcclusion = 0.0f;
    Math::Vector4f tmp;
    tmp.x = 0.0f;
    tmp.y = -1.0f;
    tmp.z = 0.0f;
    orientation.v = tmp.v;
}
