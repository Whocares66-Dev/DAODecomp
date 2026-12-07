#pragma once
#include "GraphicsStructures/ConstructObjectTask.h"
namespace Graphics { class IBaseObject; }
namespace Multithreading { class Event; }
namespace GraphicsStructures
{
class ConstructLightmapForExistingModelTask : public ConstructObjectTask
{
  public:
    void *GetParams() const
    {
        return *(void *const *)&constructedObject;
    }
    void SetParams(void *value)
    {
        *(void **)&constructedObject = value;
    }
    __declspec(property(get = GetParams, put = SetParams)) void *params;
    ConstructLightmapForExistingModelTask(Multithreading::Event *existingObject, void *event, Graphics::IBaseObject *params, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask()
    {
    }
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
