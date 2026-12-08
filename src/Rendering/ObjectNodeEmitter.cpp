// The functions 0x0053DAB0..0x0053DEC0 in exe order; which original object they belong to is not proven (the
// emitter unit from 0x0053DEF0 on is src/Rendering/AgeMapKey.cpp).

#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32
#define WIN32
#endif
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

#include "GraphicsStructures/EmitterFlipbook.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include <windows.h>
#include "dao_x87.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/PhysicsActor.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h"
#include "Math/Matrix4x4f.h"
#include <ostream>
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"
#include "GraphicsStructures.h"
#include "Math/Math.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/ShadowMaps.h"

// 0x0046C760, instantiated in Object.cpp.
extern template __declspec(nothrow) void std::vector<GraphicsStructures::EmitterAttachmentShape>::_Tidy();

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

float __cdecl GetShapeVolume(NxShape *shape);

} // namespace Physics

namespace Math
{

}

extern const double DAT_00ADE210;

extern Eclipse::IGraphicsInternal *g_graphics;

// Preserve the executable's out-of-line library calls.

namespace Renderer
{
namespace ShadowMaps
{

} // namespace ShadowMaps

class RenderContext;

} // namespace Renderer

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0[3];

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

// From
// src/Rendering/0x0053DAB0_GraphicsStructures_EmitterFlipbook_EmitterFlipbook.cpp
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
        return &this->params.life;
    case 7:
        return &this->params.lifeRange;
    case 8:
        return &this->params.birthrate;
    case 9:
        return &this->params.birthrateRange;
    case 10:
        return &this->params.initialSpeed;
    case 11:
        return &this->params.initialSpeedRange;
    case 12:
        return &this->params.acceleration;
    case 13:
        return &this->params.gravityMultiplier;
    case 14:
        return &this->params.initialRotationSpeed;
    case 15:
        return &this->params.initialRotationSpeedRange;
    case 0x1f:
        return &this->params.rotationalAcceleration;
    case 16:
        return &this->params.spawnSpreadX;
    case 17:
        return &this->params.spawnSpreadY;
    case 18:
        return &this->params.movementSpreadX;
    case 19:
        return &this->params.movementSpreadY;
    case 20:
        return &this->params.invMovementSpreadUpdateDelay;
    case 21:
        return &this->params.scaleRange;
    case 22:
        return &this->params.targetAttraction;
    case 23:
        return &this->params.targetRadius;
    case 0x1c:
        return &this->params.ageMapColorMultiplier[0];
    case 0x1d:
        return &this->params.ageMapScaleXMultiplier;
    case 0x1e:
        return &this->params.ageMapScaleYMultiplier;
    case 0x20:
        return &this->params.worldAxisAcceleration.v;
    case 0x25:
        if (this->splatObject != 0)
        {
            return &this->splatObject->colourMultiplier.x;
        }
        return 0;
    default:
        return ObjectNode::GetExportValue(tag, isObjectLevel);
    }
}

// FUNCTION: 0x0053DC80
void GraphicsStructures::ObjectNodeEmitter::LockSplatBuffer()
{
    return splatObject->vertexPool->Lock();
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

// From src/Core/0x0053DD70_Math_Vector4f_Saturate.cpp
// FUNCTION: 0x0053DD70
void Math::Vector4f::Saturate()
{
    x = MAX(0.0f, MIN(1.0f, x));
    y = MAX(0.0f, MIN(1.0f, y));
    z = MAX(0.0f, MIN(1.0f, z));
    w = MAX(0.0f, MIN(1.0f, w));
}

// From src/Core/0x0053DEC0_Math_Vector4f_Scaled.cpp
// FUNCTION: 0x0053DEC0
Math::Float4 Math::Vector4f::Scaled(float s) const
{
    Float4 out;
    out.x = s * x;
    out.y = y * s;
    out.z = z * s;
    out.w = s * w;
    return out;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GraphicsStructures::ObjectNodeEmitter::vf94()
{
}

extern const int DAT_00AF7EA0 = 5;
