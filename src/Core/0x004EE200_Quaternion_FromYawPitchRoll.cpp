// Candidate for 0x004EE200 Quaternion::FromYawPitchRoll.

struct Vector3 {
    float x;
    float y;
    float z;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    static Vector3* UnitX() { static Vector3 s_vector(1.0f, 0.0f, 0.0f); return &s_vector; }
    static Vector3* UnitY() { static Vector3 s_vector(0.0f, 1.0f, 0.0f); return &s_vector; }
    static Vector3* UnitZ() { static Vector3 s_vector(0.0f, 0.0f, 1.0f); return &s_vector; }
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
};

// FUNCTION: 0x004EE200
Quaternion Quaternion::FromYawPitchRoll(float yaw, float pitch, float roll)
{
    roll = roll * 0.017453279346227646;
    yaw = yaw * 0.017453279346227646;
    pitch = pitch * 0.017453279346227646;
    const float* ay = (const float*)Vector3::UnitY();
    const float* ax = (const float*)Vector3::UnitX();
    const float* az = (const float*)Vector3::UnitZ();
    Quaternion qY;
    Quaternion qX;
    Quaternion qZ;
    return Quaternion::Multiply(
        Quaternion::Multiply(*qZ.FromAxisAngle(az, yaw), *qX.FromAxisAngle(ax, pitch)),
        *qY.FromAxisAngle(ay, roll));
}
