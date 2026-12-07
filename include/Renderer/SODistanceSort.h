#pragma once
#include "Renderer/ISubmissionOperation.h"
#include <xmmintrin.h>
#include "Renderer/SQObjectVector.h"

#include "Math/Vector3.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
struct CameraDistanceGreater;
class SODistanceSort : public ISubmissionOperation
{
  public:
    SODistanceSort(int farthest);
    virtual void Execute(void *nodes);
    virtual int Get();
    static float __cdecl DistanceSquaredToEye(Graphics::IRenderableNode *object);
    static Vector3 s_eyePosition;
    void SortFarthestFirst(CameraDistanceGreater &pred);
    int farthest;
};
struct CameraDistanceGreater
{
    unsigned char dummy;
    bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b) const
    {
        return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
    }
};
} // namespace Renderer

inline bool Renderer::CameraDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b) const
{
    return SODistanceSort::DistanceSquaredToEye(a) < SODistanceSort::DistanceSquaredToEye(b);
}
