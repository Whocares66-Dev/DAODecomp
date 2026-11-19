// Candidate for 0x004D4C90 Vector3::AngleBetween. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float AngleBetweenRadians(const Vector3* a, const Vector3* b);
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

// FUNCTION: 0x004D4C90
float Vector3::AngleBetween(const Vector3* a, const Vector3* b)
{
    float r = AngleBetweenRadians(a, b);
    return (float)(r * 57.29582595825195);
}
