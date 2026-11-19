namespace Math {
class VectorUA4f {
public:
    static bool __cdecl EqualsHomogeneous(void* a, void* b);
    static bool __cdecl NotEqualsHomogeneous(void* a, void* b);
};
}

// FUNCTION: 0x004D4930
bool __cdecl Math::VectorUA4f::NotEqualsHomogeneous(void* a, void* b)
{
    bool r = Math::VectorUA4f::EqualsHomogeneous(a, b);
    return !r;
}
