#pragma once

#include <xmmintrin.h>
#include "Math/Vector4f.h"

namespace Renderer
{
struct Vec4;
class Node
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void unk74(Vec4 *out);
};
} // namespace Renderer

namespace Renderer
{
class NodePositionDistanceLess
{
  public:
    NodePositionDistanceLess()
    {
    }
    __forceinline NodePositionDistanceLess(const Math::Vector4f &p) : x(p.x), y(p.y), z(p.z)
    {
    }
    NodePositionDistanceLess(const NodePositionDistanceLess &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    bool operator()(Node *a, Node *b);
    float x;
    float y;  // +0x4 own, 3 files; also: ? y (used, 4 files)
    float z;  // +0x8 own, 3 files; also: float x, y, z (used, 3 files), ? z (used,
              // 1 files)
    int unk3; // +0xC used, 3 files; also: ? unkC (used, 1 files)
};
} // namespace Renderer
