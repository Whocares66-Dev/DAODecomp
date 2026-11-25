#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/ParticleVertexPool.h"

// FUNCTION: 0x0053DCB0
void GraphicsStructures::ObjectNodeEmitter::FadeOut()
{
    if (distanceFade > 0.0f) {
        distanceFadeDirection = -1.0f;
    }
}
