// Candidate for 0x0052E6D0 Quaternion::FromYawPitchRoll (radians, unscaled).

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static Quaternion* FromYawPitchRoll(Quaternion* __restrict out, float x, float y, float z);
};

// FUNCTION: 0x0052E6D0
Quaternion* Quaternion::FromYawPitchRoll(Quaternion* __restrict out, float x, float y, float z)
{
    static unsigned s_guard2;
    static float s_axisX2[3];
    static float s_axisY2[3];
    static float s_axisZ2[3];
    if ((s_guard2 & 1) == 0) {
        s_axisX2[0] = 1.0f;
        s_guard2 |= 1;
        s_axisX2[1] = 0.0f;
        s_axisX2[2] = 0.0f;
    }
    if ((s_guard2 & 2) == 0) {
        s_axisY2[0] = 0.0f;
        s_axisY2[2] = 0.0f;
        s_guard2 |= 2;
        s_axisY2[1] = 1.0f;
    }
    if ((s_guard2 & 4) == 0) {
        s_axisZ2[0] = 0.0f;
        s_axisZ2[1] = 0.0f;
        s_guard2 |= 4;
        s_axisZ2[2] = 1.0f;
    }
    out->FromAxisAngle(s_axisX2, x);
    Quaternion qY;
    qY.FromAxisAngle(s_axisY2, y);
    Quaternion qZ;
    qZ.FromAxisAngle(s_axisZ2, z);
    Quaternion* result = out;
    *result = Quaternion::Multiply(*result, qY);
    *result = Quaternion::Multiply(*result, qZ);
    return result;
}
