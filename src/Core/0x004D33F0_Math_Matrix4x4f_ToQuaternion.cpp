#include <math.h>

namespace Math {
class Matrix4x4f {
public:
    float m[16];
    void ToQuaternion(float* out, float scale);
};
}

// FUNCTION: 0x004D33F0
void Math::Matrix4x4f::ToQuaternion(float* out, float scale)
{
    int next[3];
    float q[4];
    float A[9];
    Matrix4x4f M = *this;
    float inv = 1.0f / scale;
    next[0] = 1;
    next[1] = 2;
    next[2] = 0;
    M.m[0] = M.m[0] * inv;
    M.m[1] = M.m[1] * inv;
    M.m[2] = M.m[2] * inv;
    M.m[4] = M.m[4] * inv;
    M.m[5] = M.m[5] * inv;
    M.m[6] = M.m[6] * inv;
    M.m[8] = M.m[8] * inv;
    M.m[9] = M.m[9] * inv;
    M.m[10] = M.m[10] * inv;
    A[0] = M.m[0];
    A[3] = M.m[1];
    A[6] = M.m[2];
    A[1] = M.m[4];
    A[4] = M.m[5];
    A[7] = M.m[6];
    A[2] = M.m[8];
    A[5] = M.m[9];
    A[8] = M.m[10];

    float tr = (M.m[5] + M.m[0]) + M.m[10];
    if (tr > 0.0) {
        float s = (float)sqrt(1.0 + (double)tr);
        out[3] = (float)(s * 0.5);
        float f = (float)(0.5 / s);
        out[0] = (M.m[9] - M.m[6]) * f;
        out[1] = (M.m[2] - M.m[8]) * f;
        out[2] = (M.m[4] - M.m[1]) * f;
        return;
    }
    int i = (M.m[5] > M.m[0]) ? 1 : 0;
    if (A[i * 4] < M.m[10])
        i = 2;
    int j = next[i];
    int k = next[j];
    float s = (float)sqrt(1.0 + (double)(A[i * 4] - (A[k * 4] + A[j * 4])));
    q[i] = (float)(s * 0.5);
    if (s != 0.0f) s = (float)(0.5 / s);
    float f = s;
    q[3] = (A[j * 3 + k] - A[k * 3 + j]) * f;
    q[j] = (A[i * 3 + j] + A[j * 3 + i]) * f;
    q[k] = (A[i * 3 + k] + A[k * 3 + i]) * f;
    out[0] = q[0];
    out[1] = q[1];
    out[2] = q[2];
    out[3] = q[3];
}
