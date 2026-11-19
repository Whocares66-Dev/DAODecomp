#include <xmmintrin.h>
#include <stdlib.h>

namespace Math {
class Matrix4x4f {
public:
    static void* GetIdentity();
};
}

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

struct ZeroVec4 {
    float x;
    float y;
    float z;
    float w;
    ZeroVec4() : x(0), y(0), z(0), w(0) {}
};

struct IdentityQuat {
    float x;
    float y;
    float z;
    float w;
    IdentityQuat() : x(0), y(0), z(0), w(1) {}
};

namespace Stub {
void __cdecl NoOp();
namespace Vector4One {
extern Vector4f s_vector;
extern int s_guard;
}
}

class ProbeSource;

namespace Renderer {
class RenderContext {
public:
    __m128 projection[4];
    __m128 objectMatrix[4];
    __m128 partMatrix[4];
    int unkC0[4];
    Vector4f externalColor;
    float flipbookCoord;
    void* drawnObject;
    ProbeSource* probe;
    int unkEC;
    __m128 viewMatrix[4];
    int unk130[4];
    bool unk140;
    void* currentShaderParam;
    RenderContext();
};
}

// FUNCTION: 0x00466120
Renderer::RenderContext::RenderContext()
{
    __m128* m = (__m128*)Math::Matrix4x4f::GetIdentity();
    projection[0] = m[0];
    projection[1] = m[1];
    projection[2] = m[2];
    projection[3] = m[3];

    m = (__m128*)Math::Matrix4x4f::GetIdentity();
    objectMatrix[0] = m[0];
    objectMatrix[1] = m[1];
    objectMatrix[2] = m[2];
    objectMatrix[3] = m[3];

    m = (__m128*)Math::Matrix4x4f::GetIdentity();
    partMatrix[0] = m[0];
    partMatrix[1] = m[1];
    partMatrix[2] = m[2];
    partMatrix[3] = m[3];

    ((ZeroVec4*)&unkC0)->ZeroVec4::ZeroVec4();

    if ((Stub::Vector4One::s_guard & 1) == 0) {
        Stub::Vector4One::s_guard |= 1;
        Stub::Vector4One::s_vector.x = 1.0f;
        Stub::Vector4One::s_vector.y = 1.0f;
        Stub::Vector4One::s_vector.z = 1.0f;
        Stub::Vector4One::s_vector.w = 1.0f;
        atexit(Stub::NoOp);
    }
    {
        int* s = (int*)&Stub::Vector4One::s_vector;
        int* d = (int*)&externalColor;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }

    flipbookCoord = 0.0f;
    drawnObject = 0;
    probe = 0;
    unkEC = 0;

    m = (__m128*)Math::Matrix4x4f::GetIdentity();
    viewMatrix[0] = m[0];
    viewMatrix[1] = m[1];
    viewMatrix[2] = m[2];
    viewMatrix[3] = m[3];

    ((IdentityQuat*)&unk130)->IdentityQuat::IdentityQuat();
    unk140 = false;
}
