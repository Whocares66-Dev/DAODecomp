#pragma once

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
}

namespace GraphicsStructures {
class RemoteMaterial {
public:
    void* GetChannelField(int id);
    RemoteMaterial(Object* ownerObject, const void* decalName, const void* tint, float fresnelFalloff, bool invertFresnel, float alpha);
    Math::Vector4f tint;
    std::wstring decalName;  // +0x10 own, 1 files; also: std::wstring name (used, 1 files)
    float fresnelFalloff;  // +0x2C own, 2 files; also: float f2c (used, 1 files)
    bool invertFresnel;  // +0x30 own, 2 files
    char pad_0031[0x3];  // +0x31 unproven
    float alpha;  // +0x34 own, 2 files; also: float f34 (used, 1 files)
    Object* owner;  // +0x38 own, 1 files; also: GraphicsStructures::Object* owner (structs.csv, 1 files)
    char pad_003C[0x4];  // +0x3C to the end, unproven
};
}

