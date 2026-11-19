namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(const void* src);
};
}

// FUNCTION: 0x00933D70
Math::VectorUA4f::VectorUA4f(const void* src)
{
    const int* p = (const int*)src;
    *(int*)&x = p[0];
    *(int*)&y = p[1];
    *(int*)&z = p[2];
    *(int*)&w = p[3];
}
