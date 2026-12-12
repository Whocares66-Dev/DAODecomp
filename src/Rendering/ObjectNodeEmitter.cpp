// The original object for 0x0053DAB0..0x0053DD70 is uncertain. AgeMapKey.cpp contains the emitter code
// starting at 0x0053DEF0.

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "GraphicsStructures/EmitterFlipbook.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "Math/PointUA4f.h"
#include "Math/Vector4f.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: 0x0053DAB0
GraphicsStructures::EmitterFlipbook::EmitterFlipbook()
{
    framesPerSecond = 0.0f;
    flag0 = 0;
    flag1 = 1;
    flag2 = 1;
    flag3 = 0;
    flag8 = 0;
}

// FUNCTION: 0x0053DAD0
void *GraphicsStructures::ObjectNodeEmitter::GetExportValue(int tag, unsigned char *isObjectLevel)
{
    if (isObjectLevel != 0)
    {
        *isObjectLevel = 0;
    }
    switch (tag)
    {
    case 6:
        return &params.life;
    case 7:
        return &params.lifeRange;
    case 8:
        return &params.birthrate;
    case 9:
        return &params.birthrateRange;
    case 10:
        return &params.initialSpeed;
    case 11:
        return &params.initialSpeedRange;
    case 12:
        return &params.acceleration;
    case 13:
        return &params.gravityMultiplier;
    case 14:
        return &params.initialRotationSpeed;
    case 15:
        return &params.initialRotationSpeedRange;
    case 0x1f:
        return &params.rotationalAcceleration;
    case 16:
        return &params.spawnSpreadX;
    case 17:
        return &params.spawnSpreadY;
    case 18:
        return &params.movementSpreadX;
    case 19:
        return &params.movementSpreadY;
    case 20:
        return &params.invMovementSpreadUpdateDelay;
    case 21:
        return &params.scaleRange;
    case 22:
        return &params.targetAttraction;
    case 23:
        return &params.targetRadius;
    case 0x1c:
        return &params.ageMapColorMultiplier;
    case 0x1d:
        return &params.ageMapScaleXMultiplier;
    case 0x1e:
        return &params.ageMapScaleYMultiplier;
    case 0x20:
        return &params.worldAxisAcceleration;
    case 0x25:
        if (splatObject != 0)
        {
            return &splatObject->colourMultiplier;
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}

// FUNCTION: 0x0053DC80
void GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    splatObject->vertexPool->Lock();
}

// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}

// FUNCTION: 0x0053DCA0
const ECBase::ECString &GraphicsStructures::ObjectNodeEmitter::GetPhysicsMaterial() const
{
    return text;
}

// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f)
    {
        distanceFadeDirection = -1.0f;
    }
}

// FUNCTION: 0x0053DCD0
void GraphicsStructures::ObjectNodeEmitter::FadeIn()
{
    if (distanceFade < 1.0f)
    {
        distanceFadeDirection = 1.0f;
    }
}

// The header's inline UnitZW, emitted here out of line.
// FUNCTION: 0x0053DD30 Math::Vector4f::UnitZW
extern __declspec(selectany) const Math::Vector4f *(__cdecl *const g_vector4fUnitZW)() = &Math::Vector4f::UnitZW;

// FUNCTION: 0x0053DD70
void Math::PointUA4f::Saturate()
{
    x = MAX(0.0f, MIN(1.0f, x));
    y = MAX(0.0f, MIN(1.0f, y));
    z = MAX(0.0f, MIN(1.0f, z));
    w = MAX(0.0f, MIN(1.0f, w));
}

// The emitter and both sprite vftables share the no-op at 0x005BDCF0 in slot 37.
void GraphicsStructures::ObjectNodeEmitter::vf94()
{
}

extern const int DAT_00AF7EA0 = 5;
