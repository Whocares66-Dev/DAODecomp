#pragma once
#include "Multithreading/Task.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ConstructTask.h"
#include "GraphicsStructures/ObjectParams.h"
class QueueOwner;
namespace Multithreading {
class Event;
}
namespace GraphicsStructures {
class ConstructObjectTask : public ConstructTask {
public:
  virtual ~ConstructObjectTask();
  virtual int Execute(float);
  ConstructObjectTask(void *, void *, int, int);
  void Reset(void *, void *, int, int);
  ConstructObjectTask();
  ConstructObjectTask(void *, void *, void *, int, int, int, void *, void *,
                      int, int);
  void *unk1C;
  ObjectParams unk20;
  int unkAC;
  int unkB0;
};
} // namespace GraphicsStructures
