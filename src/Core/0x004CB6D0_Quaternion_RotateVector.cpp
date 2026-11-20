struct Vector3 {
    float x;
    float y;
    float z;
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

static __forceinline float TwiceDiffTimes(float a, float b, float c)
{
    return (a - b) * 2.0 * c;
}

// FUNCTION: 0x004CB6D0
Vector3* Quaternion::RotateVector(Vector3* out, const Quaternion* q, const Vector3* v)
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
    Vector3 r;
    r.x = v->x * (1.0 - (zz + yy) * 2.0)
        + (yx - zw) * 2.0 * v->y
        + (wy + zx) * 2.0 * v->z;
    r.y = (1.0 - (zz + xx) * 2.0) * v->y
        + (yx + zw) * 2.0 * v->x
        + (zy - wx) * 2.0 * v->z;
    r.z = v->x * ((zx - wy) * 2.0) + (wx + zy) * 2.0 * v->y + (1.0 - (xx + yy) * 2.0) * v->z;
    *out = r;
    return out;
}
