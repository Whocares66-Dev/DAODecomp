#pragma once
#include "Umbra/Commander.h"

struct Vector3f;
namespace Math
{
class Vector4f;
}
namespace Umbra
{
class Matrix4x4;
}

namespace Renderer
{
class IUmbraRenderer
{
  public:
    virtual ~IUmbraRenderer();
    virtual bool CreateQuery(int key) = 0;
    virtual void DestroyQuery(int key) = 0;
    virtual void BeginQuery(int key) = 0;
    virtual int EndQuery(int key) = 0;
    virtual bool GetQueryResult(int key, int *data, bool flush) = 0;
    virtual void BeginBatch() = 0;
    virtual void EndBatch() = 0;
    virtual void DrawQuery(Umbra::Commander::OcclusionQuery *query) = 0;
    virtual void SetCamera(const Umbra::Matrix4x4 *cellToCamera, const Umbra::Matrix4x4 *projection, Math::Vector4f *eye,
                           Math::Vector4f *target, Math::Vector4f *up) = 0;
    virtual void DrawLine(const Vector3f *from, const Vector3f *to, const Math::Vector4f *color) = 0;
    virtual void FlushLines() = 0;
};
} // namespace Renderer
