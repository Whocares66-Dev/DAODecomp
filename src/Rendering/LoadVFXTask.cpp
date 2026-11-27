#include "LoadVFXTask.h"

// FUNCTION: 0x0079D360
LoadVFXTask::LoadVFXTask(unsigned int handle, const VFXParams *params,
                         float scale)
    : Multithreading::Task(5) {
  data.handle = handle;
  data.a = params->a;
  data.b = params->b;
  *(int *)&data.c = params->c;
  data.d = params->d;
  data.s = scale;
}

// The original destructor omits the vftable store; keep constructor emission
// above.
class __declspec(novtable) LoadVFXTask;
// FUNCTION: 0x0079D3C0
LoadVFXTask::~LoadVFXTask() {}

// FUNCTION: 0x0079ED10
int LoadVFXTask::Execute(float unused) {
  VfxManager::Get()->LoadAndPlace(
      (void **)&data.handle, reinterpret_cast<VisualEffectParams *>(&data.a), 0,
      data.s);
  delete this;
  return 3;
}
