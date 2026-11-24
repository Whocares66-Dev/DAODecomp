#include "../../include/GraphicsStructures/EmitterUpdateTask.h"

typedef void (__thiscall *EmitterSlotFn)(void* self, int flag, float value);

// From src/Rendering/0x0053E340_GraphicsStructures_EmitterUpdateTask_Execute.cpp
// FUNCTION: 0x0053E340
int GraphicsStructures::EmitterUpdateTask::Execute(float unused)
{
    void* e = this->emitter;
    void** vtable = *(void***)e;
    ((EmitterSlotFn)vtable[0x88 / 4])(e, 0, -1.0f);
    return 3;
}
GraphicsStructures::EmitterUpdateTask* CreateEmitterUpdateTaskForVtable() { return new GraphicsStructures::EmitterUpdateTask(0); }
