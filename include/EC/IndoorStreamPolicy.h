#pragma once

#include <xmmintrin.h>

class Layout;
class Chunk;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class ILayoutPolicy {
public:
    ILayoutPolicy() { baseUnk4 = 4; }
    virtual ~ILayoutPolicy() {}
    virtual void Decide(Layout* a, int b, Chunk* c, int* out) = 0;
    int baseUnk4;
};

class IFoo {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14();
    virtual bool vf15(int v);
};

class Holder {
public:
    char pad0[0x68];
    IFoo* obj68;
};

class Layout {
public:
    char pad0[0x4e0];
    Holder* holder4e0;
    char pad1[0x550 - 0x4e4];
    Vec4 vec550;
};

namespace Math {
class AABB {
public:
    float DistanceSquared(const Vec4* p);
};
}

class Chunk {
public:
    char pad0[0x14];
    int unk14;
    char pad1[0x120 - 0x18];
    Math::AABB box120;
};

namespace EC {
class IndoorStreamPolicy : public ILayoutPolicy {
public:
    virtual ~IndoorStreamPolicy() {}
    virtual void Decide(Layout* a, int b, Chunk* c, int* out);  // override slot 1, matched, 0x005D3FA0
    IndoorStreamPolicy(float nearDistance, float farDistance);
    float nearSq;  // +0x8 own, 2 files
    float unkC;  // +0xC own, 2 files
    float unk10;  // +0x10 own, 2 files
};
}

