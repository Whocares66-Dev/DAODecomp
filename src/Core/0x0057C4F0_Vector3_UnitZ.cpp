class Vector3 {
public:
    float x;
    float y;
    float z;
    static float* UnitZ();
};

// FUNCTION: 0x0057C4F0
float* Vector3::UnitZ()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 0.0f;
        s_vector.y = 0.0f;
        s_vector.z = 1.0f;
    }
    return &s_vector.x;
}
