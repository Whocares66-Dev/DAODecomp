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

namespace GraphicsStructures {
class ObjectHeader {
public:
    int pad0[2];
};

class ObjectTintBase {
public:
    void SetTintAlpha(const float* alpha);
private:
    int pad0[0x2bc / 4];
    float tintX;
    float tintY;
    float tintZ;
};

class Object : public ObjectHeader, public ObjectTintBase {
public:
    void ApplyTintColor(const Math::VectorUA4f& tint);
};
}

// FUNCTION: 0x00546970
void GraphicsStructures::ObjectTintBase::SetTintAlpha(const float* alpha)
{
    reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 8)->ApplyTintColor(Math::VectorUA4f(tintX, tintY, tintZ, *alpha));
}
