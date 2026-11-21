namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
    static Vector4f* __cdecl Cross(Vector4f* out, const Vector4f* a, const Vector4f* b);
};
}

// FUNCTION: 0x004CB510
Math::Vector4f* __cdecl Math::Vector4f::Cross(Vector4f* out, const Vector4f* a, const Vector4f* b) {
    Math::Vector4f la;
    Math::Vector4f lb;
    la.x = ((const float*)a)[0];
    la.y = ((const float*)a)[1];
    la.z = ((const float*)a)[2];
    la.w = ((const float*)a)[3];
    lb.x = ((const float*)b)[0];
    lb.y = ((const float*)b)[1];
    lb.z = ((const float*)b)[2];
    lb.w = ((const float*)b)[3];
    la.NormalizeW();
    lb.NormalizeW();
    __declspec(align(16)) Math::Vector4f t;
    float inv = lb.w != 0.0f ? 1.0f / lb.w : 1.0f;
    t.x = lb.x * inv;
    t.y = *(volatile float*)&lb.y * inv;
    t.z = lb.z * inv;
    t.w = 0.0f;
    inv = la.w != 0.0f ? 1.0f / la.w : 1.0f;
    Math::Vector4f u;
    u.x = la.x * inv;
    u.y = la.y * inv;
    u.z = la.z * inv;
    float* o = (float*)out;
    o[0] = t.z * u.y - t.y * u.z;
    o[1] = t.x * u.z - t.z * u.x;
    o[2] = t.y * u.x - t.x * u.y;
    return out;
}
