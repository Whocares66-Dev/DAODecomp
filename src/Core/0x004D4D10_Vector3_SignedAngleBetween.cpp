// Candidate for 0x004D4D10 Vector3::SignedAngleBetween. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float SignedAngleBetweenRadians(void* a, void* b);
    static float SignedAngleBetween(void* a, void* b);
};

// FUNCTION: 0x004D4D10
float Vector3::SignedAngleBetween(void* a, void* b)
{
    float r = SignedAngleBetweenRadians(a, b);
    return r * 57.29582595825195;
}
