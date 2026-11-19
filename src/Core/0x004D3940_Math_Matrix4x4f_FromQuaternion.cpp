namespace Math {
class Matrix4x4f {
public:
    static void __cdecl FromQuaternion(float* out, const float* quaternion);
};
}

// FUNCTION: 0x004D3940
void __cdecl Math::Matrix4x4f::FromQuaternion(float* out, const float* quaternion)
{
    float x = quaternion[0];
    float y = quaternion[1];
    float z = quaternion[2];
    float w = quaternion[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (float)(((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[3] = 0.0f;
    out[4] = (float)(z * w2 + xy2);
    double t = sw - sx;
    out[5] = (float)((t + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[7] = 0.0f;
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((t - sy) + sz);
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}
