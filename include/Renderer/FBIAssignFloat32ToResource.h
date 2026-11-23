#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer {
class FBFloat32Resource {
public:
    int pad0;
    int type4;
    void SetValue(float value);
};



class FBIAssignFloat32ToResource : public FrameBufferInstruction {
public:
    FBIAssignFloat32ToResource(FBFloat32Resource* resource, float value);
    virtual void Execute();
    FBFloat32Resource* target;
    float value;
};
}
