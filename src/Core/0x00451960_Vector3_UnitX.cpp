// Candidate for 0x00451960 Vector3::UnitX. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float* UnitX();
};

// FUNCTION: 0x00451960
float* Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}
