class Vector3 {
public:
    float x;
    float y;
    float z;
    static float Dot3(const float* a, const float* b);
};

// FUNCTION: 0x008D8B60
float Vector3::Dot3(const float* a, const float* b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}
