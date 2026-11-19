class Vector3 {
public:
    float x;
    float y;
    float z;
    void* FromHomogeneous(void* v);
};

// FUNCTION: 0x004CB4D0
void* Vector3::FromHomogeneous(void* v)
{
    float* p = (float*)v;
    float inv;
    if (p[3] != 0.0f) {
        inv = 1.0f / p[3];
    } else {
        inv = 1.0f;
    }
    x = inv * p[0];
    y = p[1] * inv;
    z = inv * p[2];
    return this;
}
