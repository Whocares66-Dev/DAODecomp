#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    static void* GetIdentity();
    float m[16];
};
}

namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void Reset();

private:
    Math::Matrix4x4f projection;
    Math::Matrix4x4f projectionView;
    Math::Matrix4x4f textureMatrix;
    float sliceStart;
    float sliceEnd;
    int pad1[(0x678 - 0xC8) / 4];
    bool previousBoundsValid;
    char pad2[0x67C - 0x679];
    unsigned int casterCount;
    int pad3[(0x6A0 - 0x680) / 4];
    void* shadowTarget;
    void* clearFilter;
};

}
}

__forceinline static void CopyMatrixRows(float* __restrict dst, float* __restrict src)
{
    *(__m128*)&dst[0] = *(__m128*)&src[0];
    *(__m128*)&dst[4] = *(__m128*)&src[4];
    *(__m128*)&dst[8] = *(__m128*)&src[8];
    *(__m128*)&dst[12] = *(__m128*)&src[12];
}

// FUNCTION: 0x00451D00
void Renderer::ShadowMaps::Partition::Reset()
{
    sliceStart = 0.0f;
    sliceEnd = 1.0f;
    CopyMatrixRows(projection.m, (float*)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(projectionView.m, (float*)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(textureMatrix.m, (float*)Math::Matrix4x4f::GetIdentity());
    shadowTarget = 0;
    clearFilter = 0;
    previousBoundsValid = false;
    casterCount = 0;
}
