class Vector3 {
public:
    float x;
    float y;
    float z;
    static int __cdecl Equals(const Vector3* a, const Vector3* b);
};

// FUNCTION: 0x004D4EB0
int __cdecl Vector3::Equals(const Vector3* a, const Vector3* b)
{
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        return 1;
    }
    return 0;
}
