namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(float x, float y, float z, float w);
};
}

// FUNCTION: 0x004D4DD0
Math::VectorUA4f::VectorUA4f(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}
