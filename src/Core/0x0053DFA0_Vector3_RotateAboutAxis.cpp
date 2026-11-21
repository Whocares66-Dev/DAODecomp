#include <dao_x87.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static Vector3* RotateAboutAxis(Vector3* __restrict out, const Vector3* v, const Vector3* axis, float angle);
};

// FUNCTION: 0x0053DFA0
Vector3* Vector3::RotateAboutAxis(Vector3* __restrict out, const Vector3* v, const Vector3* axis, float angle)
{
    float c;
    float s;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    double xyt = (double)(axis->y * (t * axis->x));
    double zs = (double)(axis->z * s);
    double x = axis->x;
    double xzt = (double)(axis->z * (t * axis->x));
    double ys = (double)(axis->y * s);
    Vector3 r;
    r.x = ((x * x - 1.0f) * t + 1.0f) * v->x + (xyt - zs) * v->y + (ys + xzt) * v->z;
    r.y = (xyt + zs) * v->x + ((axis->y * axis->y - 1.0f) * t + 1.0f) * v->y + (axis->y * t * axis->z - axis->x * s) * v->z;
    double zy = (axis->y * t * axis->z + axis->x * s) * v->y;
    r.z = zy + (xzt - ys) * v->x + ((axis->z * axis->z - 1.0f) * t + 1.0f) * v->z;
    *out = r;
    return out;
}
