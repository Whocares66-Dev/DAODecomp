namespace Math {
class Matrix4x4f {
public:
    float v[16];
    static Matrix4x4f* __cdecl FromQuaternionTranslationScale(Matrix4x4f* out, const float* q, const float* translation, const float* scale);
};
}

// FUNCTION: 0x004D3E30
Math::Matrix4x4f* __cdecl Math::Matrix4x4f::FromQuaternionTranslationScale(Matrix4x4f* out, const float* q, const float* translation, const float* scale)
{
    float* o = out->v;
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    o[0] = (((sx + sw) - sy) - sz) * scale[0];
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    o[1] = (float)((xy2 - z * w2) * scale[1]);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    o[2] = (float)((zx2 + yw2) * scale[2]);
    o[4] = (float)((z * w2 + xy2) * scale[0]);
    double wwxx = sw - sx;
    o[5] = (float)(((wwxx + sy) - sz) * scale[1]);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    o[6] = (float)((yz2 - xw2) * scale[2]);
    o[8] = (float)((zx2 - yw2) * scale[0]);
    o[9] = (float)((xw2 + yz2) * scale[1]);
    o[10] = (float)(((wwxx - sy) + sz) * scale[2]);
    o[12] = 0.0f;
    o[13] = 0.0f;
    o[14] = 0.0f;
    o[3] = translation[0];
    o[7] = translation[1];
    o[11] = translation[2];
    o[15] = 1.0f;
    return out;
}
