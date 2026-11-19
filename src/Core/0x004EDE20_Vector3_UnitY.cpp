// Candidate for 0x004EDE20 Vector3::UnitY. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static void* UnitY();
};

// FUNCTION: 0x004EDE20
void* Vector3::UnitY()
{
    static unsigned s_guard;
    static Vector3 s_vector;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 0.0f;
        s_vector.y = 1.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector;
}
