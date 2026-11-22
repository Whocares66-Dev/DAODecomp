#pragma once
#pragma auto_inline(off)
#include <xmmintrin.h>
#include "Renderer/SQObjectVector.h"

struct Vector3 { float x, y, z; };

namespace Graphics { class IRenderableNode; }

namespace Renderer {
struct CameraDistanceGreater;
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute(void* nodes);
    virtual void ExecuteOnObject();
    virtual int Get();
    ISubmissionOperation(void* arg);
    int unk4;
    void** unk8;
};
class SODistanceSort : public ISubmissionOperation {
public:
    SODistanceSort(int farthest);
    virtual void Execute(void* nodes);
    virtual int Get();
    static float __cdecl DistanceSquaredToEye(void* object);
    static Vector3 s_eyePosition;
    void SortFarthestFirst(CameraDistanceGreater& pred);
    int farthest;
};
struct CameraDistanceGreater {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const {
        return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
    }
};
}

inline bool Renderer::CameraDistanceLess::operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const
{
    return SODistanceSort::DistanceSquaredToEye(a) < SODistanceSort::DistanceSquaredToEye(b);
}
