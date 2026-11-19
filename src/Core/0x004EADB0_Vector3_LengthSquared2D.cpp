class Vector3 {
public:
    float x;
    float y;
    float z;
    static float LengthSquared2D(float* vec);
};

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

// FUNCTION: 0x004EADB0
float Vector3::LengthSquared2D(float* vec)
{
    __declspec(align(16)) Vector3 t;
    t.x = vec[0];
    t.y = vec[1];
    t.z = 0.0f;
    float r = Len2(t);
    return r;
}
