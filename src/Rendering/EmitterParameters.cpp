#include <GraphicsStructures/EmitterParameters.h>

void *__cdecl memset(void *dst, int value, unsigned int count);

// From
// src/Rendering/0x0053E280_GraphicsStructures_EmitterParameters_EmitterParameters.cpp
// FUNCTION: 0x0053E280
GraphicsStructures::EmitterParameters::EmitterParameters()
{
    unk3C = 0.0f;
    unk40 = 0.0f;
    unk44 = 0.0f;
    unk48 = 0.0f;
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = 0.0f;
    unk6C = 0.0f;
    unk70 = 0.0f;
    unk74 = 0.0f;
    unk78 = 0.0f;
    v90.x = 0.0f;
    v90.y = 0.0f;
    v90.z = 0.0f;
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
    unk64 = -1.0f;
}
