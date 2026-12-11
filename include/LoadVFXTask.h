#pragma once
#include "Multithreading/Task.h"
#include "VfxManager.h"
struct VFXData
{
    VFXData() : params(0, -1)
    {
    }
    CCVisualEffect *handle;
    VisualEffectParams params;
    float s;
};
class LoadVFXTask : public Multithreading::Task
{
  public:
    LoadVFXTask(CCVisualEffect *handle, const VisualEffectParams *params, float scale);
    virtual ~LoadVFXTask();
    virtual int Execute(float dt);
    VFXData data; // +0x18; total LoadVFXTask size is 0x30.
};
