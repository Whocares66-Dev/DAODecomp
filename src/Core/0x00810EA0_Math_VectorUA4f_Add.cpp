namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* Add(void* out, void* other);
};
}

// FUNCTION: 0x00810EA0
void* Math::VectorUA4f::Add(void* out, void* other)
{
    float* o = (float*)out;
    float* b = (float*)other;
    o[0] = b[0] + x;
    o[1] = b[1] + y;
    o[2] = b[2] + z;
    o[3] = b[3] + w;
    return out;
}
