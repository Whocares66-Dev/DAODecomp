namespace Math {
class Matrix4x4f {
public:
    float m[16];
    __declspec(noinline) Matrix4x4f();
    Matrix4x4f Multiply3x3(const Matrix4x4f& right) const;
};
}

Math::Matrix4x4f::Matrix4x4f()
{
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[5] = 1.0f;
    m[10] = 1.1f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}

// FUNCTION: 0x00A56050
Math::Matrix4x4f Math::Matrix4x4f::Multiply3x3(const Matrix4x4f& right) const
{
    Matrix4x4f r;
    r.m[0] = right.m[0] * m[0] + right.m[4] * m[1] + right.m[8] * m[2];
    r.m[1] = right.m[1] * m[0] + right.m[5] * m[1] + m[2] * right.m[9];
    r.m[2] = right.m[2] * m[0] + right.m[6] * m[1] + m[2] * right.m[10];
    r.m[4] = m[5] * right.m[4] + m[4] * right.m[0] + right.m[8] * m[6];
    r.m[5] = right.m[5] * m[5] + right.m[1] * m[4] + right.m[9] * m[6];
    r.m[6] = right.m[6] * m[5] + right.m[2] * m[4] + right.m[10] * m[6];
    r.m[8] = m[9] * right.m[4] + m[8] * right.m[0] + right.m[8] * m[10];
    r.m[9] = m[9] * right.m[5] + m[8] * right.m[1] + right.m[9] * m[10];
    r.m[10] = right.m[6] * m[9] + m[8] * right.m[2] + right.m[10] * m[10];
    return r;
}
