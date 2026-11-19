class Vector3 {
public:
    float x;
    float y;
    float z;
    static void FromSpherical(void* out, float x, float y, float z);
    static void* FromSphericalVector(void* out, void* v);
};

// FUNCTION: 0x004D4A10
void* Vector3::FromSphericalVector(void* out, void* v)
{
    Vector3* src = (Vector3*)v;
    FromSpherical(out, src->x, src->y, src->z);
    return out;
}
