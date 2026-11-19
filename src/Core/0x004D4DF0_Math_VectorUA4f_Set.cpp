// Candidate for 0x004D4DF0 Math::VectorUA4f::Set.

namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    void Set(float x, float y, float z, float w);
};
}

// FUNCTION: 0x004D4DF0
void Math::VectorUA4f::Set(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}
