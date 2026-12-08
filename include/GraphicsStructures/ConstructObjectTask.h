#pragma once
#include "Multithreading/Task.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ConstructTask.h"
#include "GraphicsStructures/ObjectParams.h"
class QueueOwner;
namespace Multithreading
{
class Event;
}
namespace GraphicsStructures
{
class ConstructObjectTask : public ConstructTask
{
  public:
    virtual ~ConstructObjectTask();
    virtual int Execute(float);
    ConstructObjectTask(Multithreading::Event *, const ObjectParams *, int, int);
    void Reset(Multithreading::Event *, const ObjectParams *, int, int);
    ConstructObjectTask();
    ConstructObjectTask(Multithreading::Event *, const ECBase::ECString *, const ECBase::ECString *, int, int, int, void *, void *, const ECBase::ECString *, const ECBase::ECString *);
    Multithreading::Event *unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};
} // namespace GraphicsStructures
