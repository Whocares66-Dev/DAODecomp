class Vector3 {
public:
    float x;
    float y;
    float z;
    static float* Zero();
    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static float __cdecl AngleBetweenUnit(void* a, void* b);
    static float __cdecl AngleBetweenRadians(void* a, void* b);
};

__declspec(align(16)) struct AlignedVector3 {
    float x;
    float y;
    float z;
};

// FUNCTION: 0x004D4C20
float __cdecl Vector3::AngleBetweenRadians(void* a, void* b)
{
    AlignedVector3 va = { ((float*)a)[0], ((float*)a)[1], 0.0f };
    AlignedVector3 vb = { ((float*)b)[0], ((float*)b)[1], 0.0f };
    AlignedVector3 tmp;
    return AngleBetweenUnit(Vector3::Normalized((Vector3*)&vb, (Vector3*)&va),
                            Vector3::Normalized((Vector3*)&tmp, (Vector3*)&vb));
}
