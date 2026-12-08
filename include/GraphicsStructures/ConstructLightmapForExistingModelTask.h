#pragma once
#include "GraphicsStructures/ConstructObjectTask.h"
namespace Graphics { class IBaseObject; }
namespace Multithreading { class Event; }
namespace GraphicsStructures
{
class ConstructLightmapForExistingModelTask : public ConstructObjectTask
{
  public:
    ConstructLightmapForExistingModelTask(Multithreading::Event *event, const ObjectParams *params,
                                          Graphics::IBaseObject *existingObject, int word, int pool);
    virtual ~ConstructLightmapForExistingModelTask()
    {
    }
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
