class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
};

// FUNCTION: 0x004CB640
Quaternion Quaternion::Multiply(const Quaternion& a, const Quaternion& b)
{
    Quaternion r;
    r.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    r.y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
    r.z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
    r.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    return r;
}
