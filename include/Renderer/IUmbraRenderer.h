#pragma once
#include "Umbra/Commander.h"
#include "Umbra/Vector.h"

struct Vector3f;
struct D3DXVECTOR3;
namespace Umbra
{
class Matrix4x4;
}

namespace Renderer
{
// The command handlers construct Vector3f[2] with a 16-byte stride (0x0045CF20).
// getLine3D fills the first three floats of each endpoint.
inline Umbra::Vector3 &UmbraLinePoint(Vector3f &point)
{
    return reinterpret_cast<Umbra::Vector3 &>(point);
}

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
    virtual void SetCamera(const Umbra::Matrix4x4 *cellToCamera, const Umbra::Matrix4x4 *projection, D3DXVECTOR3 *eye,
                           D3DXVECTOR3 *target, D3DXVECTOR3 *up) = 0;
    virtual void DrawLine(const Vector3f *from, const Vector3f *to, const Umbra::Vector4 *color) = 0;
    virtual void FlushLines() = 0;
};
} // namespace Renderer
