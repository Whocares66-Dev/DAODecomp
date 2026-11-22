#include <xmmintrin.h>
#include <stdlib.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(void* object = 0);
    ~SynchSafePointer();
};
}

namespace std {
template <class T>
class vector {
public:
    int pad[4];
    vector(unsigned int n = 0);
    ~vector();
    void push_back(const T& v);
};
}

namespace Renderer {
class LightGroup {
public:
    int pad0[4];
    LightGroup();
    ~LightGroup();
};

class LightState {
public:
    LightGroup dynamicGroup;
    LightGroup staticGroup;
    LightGroup probeGroup;
    LightGroup ambientGroup;
    int pad40[0x35];
    Multithreading::SynchSafePointer<int> envMapHandle;
    std::vector<unsigned int> field11c;
    int pad12c;
    float irradianceRed[16];
    float irradianceGreen[16];
    float irradianceBlue[16];
    char flag1f0;
    char flag1f1;
    char pad1f2[2];
    int pad1f4[2];
    int filledGeneration;
    float sunShare;
    float unk204;
    LightState();
    void SetDefaultProbeCube();
    void Reset(int x);
};
}

static __forceinline void CopyMatrixRows(void* dst, const void* src)
{
    __m128* d = (__m128*)dst;
    const __m128* s = (const __m128*)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// FUNCTION: 0x0046B920
Renderer::LightState::LightState()
{
    sunShare = 1.0f;
    flag1f0 = 0;
    flag1f1 = 0;
    filledGeneration = -1;
    int r = rand() / 0x7fff;
    unk204 = (float)r * 0.009999999776482582;
    unsigned int p = (unsigned int)irradianceRed;
    field11c.push_back(p);
    p = (unsigned int)irradianceGreen;
    field11c.push_back(p);
    p = (unsigned int)irradianceBlue;
    field11c.push_back(p);
    SetDefaultProbeCube();
    CopyMatrixRows(irradianceRed, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceGreen, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
    Reset(0);
}
