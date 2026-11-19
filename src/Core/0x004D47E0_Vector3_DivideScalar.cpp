class Vector3 {
public:
    float x;
    float y;
    float z;
    static void* DivideScalar(void* out, void* v, float s);
};

// FUNCTION: 0x004D47E0
void* Vector3::DivideScalar(void* out, void* v, float s)
{
    s = 1.0f / s;
    ((float*)out)[0] = ((float*)v)[0] * s;
    ((float*)out)[1] = ((float*)v)[1] * s;
    ((float*)out)[2] = ((float*)v)[2] * s;
    return out;
}
