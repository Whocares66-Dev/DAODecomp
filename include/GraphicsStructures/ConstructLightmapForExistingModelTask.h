#pragma once
#include "GraphicsStructures/ConstructObjectTask.h"
namespace GraphicsStructures
{
class ConstructLightmapForExistingModelTask : public ConstructObjectTask
{
  public:
    void *GetParams() const
    {
        return *(void *const *)&unk18;
    }
    void SetParams(void *value)
    {
        *(void **)&unk18 = value;
    }
    __declspec(property(get = GetParams, put = SetParams)) void *params;
    ConstructLightmapForExistingModelTask(void *existingObject, void *event, void *params, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask()
    {
    }
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
