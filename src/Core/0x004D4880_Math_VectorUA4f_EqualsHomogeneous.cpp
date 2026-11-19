namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
};

class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    static int __cdecl EqualsHomogeneous(void* a, void* b);
};
}

// FUNCTION: 0x004D4880
int __cdecl Math::VectorUA4f::EqualsHomogeneous(void* a, void* b)
{
    __declspec(align(16)) Vector4f v[2];
    v[0].x = ((float*)a)[0];
    v[0].y = ((float*)a)[1];
    v[0].z = ((float*)a)[2];
    v[0].w = ((float*)a)[3];
    v[1].x = ((float*)b)[0];
    v[1].y = ((float*)b)[1];
    v[1].z = ((float*)b)[2];
    v[1].w = ((float*)b)[3];
    v[0].NormalizeW();
    v[1].NormalizeW();
    if (v[0].x == v[1].x && v[0].y == v[1].y && v[0].z == v[1].z && v[0].w == v[1].w) {
        return 1;
    }
    return 0;
}
