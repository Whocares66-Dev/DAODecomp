namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f(const Vector4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
}

namespace std {
struct wstring {
    int pad0[7];
    wstring(const wstring& other);
};
}

namespace GraphicsStructures {
class Object;
class RemoteMaterial {
public:
    Math::Vector4f tint;          // +0x0
    std::wstring decalName;       // +0x10
    float fresnelFalloff;         // +0x2C
    bool invertFresnel;           // +0x30
    float alpha;                  // +0x34
    Object* owner;                // +0x38
    RemoteMaterial(Object* ownerObject, const void* decalName, const void* tint, float fresnelFalloff, bool invertFresnel, float alpha);
};
}

// FUNCTION: 0x00542F70
GraphicsStructures::RemoteMaterial::RemoteMaterial(GraphicsStructures::Object* ownerObject, const void* decalName, const void* tint, float fresnelFalloff, bool invertFresnel, float alpha)
    : tint(*(const Math::Vector4f*)tint), decalName(*(const std::wstring*)decalName)
{
    this->fresnelFalloff = fresnelFalloff;
    this->alpha = alpha;
    this->invertFresnel = invertFresnel;
    this->owner = ownerObject;
}
