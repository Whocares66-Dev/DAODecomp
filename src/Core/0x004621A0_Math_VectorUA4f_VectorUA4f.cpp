namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(const VectorUA4f& o);
};
}

// FUNCTION: 0x004621A0
Math::VectorUA4f::VectorUA4f(const VectorUA4f& o)
{
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
}
