namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace(const Math::Vector4f* place);
    virtual void SetPlaceXYZ(const float* xyz);
};
}

// FUNCTION: 0x00543590
void GraphicsStructures::Object::SetPlaceXYZ(const float* xyz)
{
    __declspec(align(16)) Math::Vector4f place;
    place.x = xyz[0];
    place.y = xyz[1];
    place.z = xyz[2];
    place.w = 1.0f;
    SetPlace(&place);
}
