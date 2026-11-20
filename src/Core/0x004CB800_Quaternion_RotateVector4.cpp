struct Vec4 { float x, y, z, w; };
struct Quaternion {
    float x, y, z, w;
    static Vec4* RotateVector4(Vec4* out, const Quaternion* q, const Vec4* v);
};
// FUNCTION: 0x004CB800
Vec4* Quaternion::RotateVector4(Vec4* out, const Quaternion* q, const Vec4* v)
{
    float xx = q->x * q->x;
    float yy = q->y * q->y;
    float zz = q->z * q->z;
    float yx = q->y * q->x;
    float zx = q->z * q->x;
    float wx = q->w * q->x;
    float zy = q->z * q->y;
    float wy = q->w * q->y;
    float zw = q->z * q->w;
    Vec4 r;
    r.x = v->x * (1.0 - (zz + yy) * 2.0) + (yx - zw) * 2.0 * v->y + (wy + zx) * 2.0 * v->z;
    r.y = (1.0 - (zz + xx) * 2.0) * v->y + (yx + zw) * 2.0 * v->x + (zy - wx) * 2.0 * v->z;
    r.z = v->x * ((zx - wy) * 2.0) + (wx + zy) * 2.0 * v->y + (1.0 - (xx + yy) * 2.0) * v->z;
    r.w = v->w;
    *out = r;
    return out;
}
