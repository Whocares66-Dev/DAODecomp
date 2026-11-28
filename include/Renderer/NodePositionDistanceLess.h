#pragma once

#include <xmmintrin.h>
#include "Math/Vector4f.h"

namespace Renderer
{
struct Vec4;
// The comparator's arguments are Graphics::IRenderableNode pointers
// (EclipseUmbraCommander::command pushes them into v3); the slots carry its names.
class Node
{
  public:
    virtual void GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void GetWorldMatrix();
    virtual void GetModelWorldMatrix();
    virtual void GetName();
    virtual void Render();
    virtual void GetMaterialInstance();
    virtual void GetKind();
    virtual void vf20();
    virtual void SetTintColor();
    virtual void SetClearColor();
    virtual void vf2C();
    virtual void SetUserParameters();
    virtual void GetUserParamName();
    virtual void GetOwnerObject();
    virtual void vf3C();
    virtual void UpdateBonePalette();
    virtual void RenderPasses();
    virtual void SetMatrixParameter();
    virtual void SetVector4ArrayParameter();
    virtual void SetVectorParameter();
    virtual void SetFloatParameter();
    virtual void SetTextureParameter();
    virtual void RemoveTextureParameter();
    virtual void GetTextureDefaultName();
    virtual void SetFlagBit4();
    virtual void GetLightState();
    virtual void GetRoomId();
    virtual void GetBoundingSphere();
    virtual void GetWorldTranslationXYZ(Vec4 *out);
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
