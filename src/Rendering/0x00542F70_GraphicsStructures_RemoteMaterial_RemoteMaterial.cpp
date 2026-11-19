namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace std {
struct wstring {
    char pad0[0x1c];
    void* wstring_copy(void* source);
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
{
    const float* t = (const float*)tint;
    this->tint.x = t[0];
    this->tint.y = t[1];
    this->tint.z = t[2];
    this->tint.w = t[3];
    this->decalName.wstring_copy((void*)decalName);
    this->fresnelFalloff = fresnelFalloff;
    this->alpha = alpha;
    this->invertFresnel = invertFresnel;
    this->owner = ownerObject;
}
