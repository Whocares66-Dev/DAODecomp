#include <xmmintrin.h>
namespace Renderer {
struct __declspec(align(16)) Matrix4x4f { __m128 r0, r1, r2, r3; };
struct ICameraInternal {
    char pad0[0x30];
    unsigned char projectionDirty;
    char pad1[0xf];
    Matrix4x4f projection;
    void SetProjectionMatrix(const Matrix4x4f* matrix);
};
}
// FUNCTION: 0x004659E0
void Renderer::ICameraInternal::SetProjectionMatrix(const Matrix4x4f* matrix)
{
    projection.r0 = matrix->r0; projection.r1 = matrix->r1;
    projection.r2 = matrix->r2; projection.r3 = matrix->r3;
    projectionDirty = 0;
}
