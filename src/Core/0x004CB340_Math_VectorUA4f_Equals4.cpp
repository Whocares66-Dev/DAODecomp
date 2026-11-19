namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    static int __cdecl Equals4(float* a, float* b);
};
}

// FUNCTION: 0x004CB340
int __cdecl Math::VectorUA4f::Equals4(float* a, float* b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3]) {
        return 1;
    }
    return 0;
}
