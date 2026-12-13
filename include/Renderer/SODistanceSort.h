#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Math/Vector3.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class SODistanceSort : public ISubmissionOperation
{
  public:
    SODistanceSort(int farthest);
    virtual void Execute(ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes);
    virtual int Get();
    static float __cdecl DistanceSquaredToEye(Graphics::IRenderableNode *object);
    static Vector3 s_eyePosition;
    int farthest;
};

struct CameraDistanceLess
{
    bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b) const
    {
        return SODistanceSort::DistanceSquaredToEye(a) < SODistanceSort::DistanceSquaredToEye(b);
    }
};

struct CameraDistanceGreater
{
    bool operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b) const
    {
        return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
    }
};
} // namespace Renderer
