struct Vector3 {
    float x, y, z;

    __forceinline Vector3() {}
    __forceinline Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    __forceinline void SetX(float value) { x = value; }
    __forceinline void SetYZ(float newY, float newZ) { y = newY; z = newZ; }
};

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void RotateTwoVectors(const Vector3& in0, const Vector3& in1, Vector3& out0, Vector3& out1);
};

// FUNCTION: 0x0057BB50
void Quaternion::RotateTwoVectors(const Vector3& in0, const Vector3& in1, Vector3& out0, Vector3& out1)
{
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float yx = y * x;
    float zx = z * x;
    float wx = w * x;
    float zy = z * y;
    float wy = w * y;
    float zw = z * w;
    __declspec(align(16)) Vector3 a, b;
    __declspec(align(16)) Vector3 r0(1.0 - (yy + zz) * 2.0, (yx - zw) * 2.0, (wy + zx) * 2.0);
    __declspec(align(16)) Vector3 r1;
    r1.SetX((zw + yx) * 2.0);
    r1.y = 1.0 - (xx + zz) * 2.0;
    r1.z = (zy - wx) * 2.0;
    __declspec(align(16)) Vector3 r2((zx - wy) * 2.0, (wx + zy) * 2.0, 1.0 - (yy + xx) * 2.0);

    a.x = in0.x;
    a.SetYZ(in0.y, in0.z);
    b.x = in1.x;
    b.SetYZ(in1.y, in1.z);

    out0.x = r0.y * a.y + r0.x * a.x + r0.z * a.z;
    const double yProduct0 = static_cast<double>(a.y) * r1.y;
    out0.y = yProduct0 + r1.x * a.x + r1.z * a.z;
    out0.z = r2.y * a.y + r2.x * a.x + r2.z * a.z;
    out1.x = r0.y * b.y + r0.x * b.x + r0.z * b.z;
    const double yProduct1 = static_cast<double>(b.y) * r1.y;
    out1.y = yProduct1 + r1.x * b.x + r1.z * b.z;
    out1.z = r2.y * b.y + r2.x * b.x + r2.z * b.z;
}
