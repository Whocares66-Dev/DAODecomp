namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static Vector4f* Copy(Vector4f* dst, const Vector4f* src);
};
}

// FUNCTION: 0x008377B0
Math::Vector4f* Math::Vector4f::Copy(Math::Vector4f* __restrict dst, const Math::Vector4f* __restrict src) {
    unsigned int* d = (unsigned int*)dst;
    const unsigned int* s = (const unsigned int*)src;
    unsigned int a = s[0];
    unsigned int b = s[1];
    d[0] = a;
    d[1] = b;
    unsigned int c = s[2];
    unsigned int w = s[3];
    d[2] = c;
    d[3] = w;
    return dst;
}
