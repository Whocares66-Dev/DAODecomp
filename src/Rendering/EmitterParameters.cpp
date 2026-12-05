// The original translation unit of the object 0x0053E280..0x0053E380 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <GraphicsStructures/EmitterParameters.h>

void *__cdecl memset(void *dst, int value, unsigned int count);

#include "GraphicsStructures/Splat.h"
// From src/Rendering/0x0053E310_GraphicsStructures_Splat_Splat.cpp

#include "GraphicsStructures/EmitterUpdateTask.h"

typedef void(__thiscall *EmitterSlotFn)(void *self, int flag, float value);

// From
// src/Rendering/0x0053E280_GraphicsStructures_EmitterParameters_EmitterParameters.cpp
// FUNCTION: 0x0053E280
GraphicsStructures::EmitterParameters::EmitterParameters()
{
    spawnSpreadX = 0.0f;
    spawnSpreadY = 0.0f;
    movementSpreadX = 0.0f;
    movementSpreadY = 0.0f;
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 0.0f;
    ageMapColorMultiplier[0] = 0.0f;
    ageMapColorMultiplier[1] = 0.0f;
    ageMapColorMultiplier[2] = 0.0f;
    ageMapColorMultiplier[3] = 0.0f;
    worldAxisAcceleration.x = 0.0f;
    worldAxisAcceleration.y = 0.0f;
    worldAxisAcceleration.z = 0.0f;
    worldAccelerationX = 0.0f;
    worldAccelerationY = 0.0f;
    worldAccelerationZ = 0.0f;
    vC0.x = 0.0f;
    vC0.y = 0.0f;
    vC0.z = 0.0f;
    vD0.x = 0.0f;
    vD0.y = 0.0f;
    vD0.z = 0.0f;
    memset((void *)this, 0, 0xe0);
    targetRadius = -1.0f;
}

namespace GraphicsStructures
{
// FUNCTION: 0x0053E310
Splat::Splat()
{
    flipbookPosition = scaleY = scaleX = inverseLife = age = normalZ = normalY = normalX = positionZ = positionY =
        positionX = 0.0f;
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x0053E340_GraphicsStructures_EmitterUpdateTask_Execute.cpp
// FUNCTION: 0x0053E340
int GraphicsStructures::EmitterUpdateTask::Execute(float unused)
{
    void *e = this->emitter;
    void **vtable = *(void ***)e;
    ((EmitterSlotFn)vtable[0x88 / 4])(e, 0, -1.0f);
    return 3;
}

GraphicsStructures::EmitterUpdateTask *CreateEmitterUpdateTaskForVtable()
{
    return new GraphicsStructures::EmitterUpdateTask(0);
}
