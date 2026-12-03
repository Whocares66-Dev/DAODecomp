#pragma once

#include <xmmintrin.h>

class Layout;
class Chunk;
namespace Math
{
class Vector4f;
}

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

#include "../ILayoutPolicy.h"

class IFoo
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual bool vf15(int v);
};

class Layout
{
  public:
    // a thiscall that ignores this: the distance in x, y from pos to chunk's box120 (CCameraFixedPolicy::Decide)
    float DistanceXY(const Math::Vector4f *pos, Chunk *chunk); // 0x005C8480
    class Holder
    {
      public:
        char pad0[0x68];
        IFoo *obj68;
    };
    char pad0[0x4e0];
    Holder *holder4e0;
    char pad1[0x550 - 0x4e4];
    Vec4 vec550;
};

#include "Math/AABB.h"

class Chunk
{
  public:
    char pad0[0x14];
    int chunkId;
    char pad1[0x120 - 0x18];
    Math::AABB box120;
};

namespace EC
{
class IndoorStreamPolicy : public ILayoutPolicy
{
  public:
    virtual ~IndoorStreamPolicy(); // slot 0, body 0x005D3F70, deleting 0x005D3F80
    virtual void Decide(Layout *a, ChunkViewer *b, Chunk *c,
                        int *out); // override slot 1, matched, 0x005D3FA0
    IndoorStreamPolicy(float nearDistance, float farDistance);
    float nearSq;     // +0x8 own, 2 files
    float farInnerSq; // +0xC own, 2 files
    float farOuterSq; // +0x10 own, 2 files
};
} // namespace EC
