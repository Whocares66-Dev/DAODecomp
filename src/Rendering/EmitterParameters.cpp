#include <GraphicsStructures/EmitterParameters.h>

void *__cdecl memset(void *dst, int value, unsigned int count);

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
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 0.0f;
    vC0.x = 0.0f;
    vC0.y = 0.0f;
    vC0.z = 0.0f;
    vD0.x = 0.0f;
    vD0.y = 0.0f;
    vD0.z = 0.0f;
    memset((void *)this, 0, 0xe0);
    targetRadius = -1.0f;
}
