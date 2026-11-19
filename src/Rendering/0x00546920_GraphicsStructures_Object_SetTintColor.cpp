namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    void* SetFromVector3W(void* xyz, float w);
};
}

struct __declspec(align(16)) Vector3 {
    float x;
    float y;
    float z;
    float pad3;
    void* CopyXYZ(void* src);
};

namespace GraphicsStructures {
class Object {
public:
    void SetTintColor(void* src);
    void ApplyTintColor(void* tint);
private:
    int pad0[0x2c8 / 4];
    float tintW;
};
}

// FUNCTION: 0x00546920
void GraphicsStructures::Object::SetTintColor(void* src)
{
    Vector3 local30;
    Math::Vector4f local20;
    local30.CopyXYZ(src);
    void* tint = local20.SetFromVector3W(&local30, tintW);
    reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 8)->ApplyTintColor(tint);
}
