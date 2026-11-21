#pragma once

namespace ECBase {
struct ECString { int unk0; };
template <class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    void* operator=(void* other);
    int unk0[4];
};
}

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3& o) { x = o.x; y = o.y; z = o.z; }
    float& operator[](int i) { return (&x)[i]; }
};
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
};
namespace CutscenePlayer {
class BindRecord {
public:
    BindRecord(const BindRecord* src);
    void* operator=(void* src);
    unsigned int objectId;
    Vec3 position;
    Vec3 facing;
    Vec3 finalPos;
    Quaternion finalOri;
    bool putBack;
    ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
};
}
