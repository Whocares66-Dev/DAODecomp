#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/ParticleVertexPool.h"

// FUNCTION: 0x0053EB80
void GraphicsStructures::ObjectNodeEmitter::CollectResourceFootprint(void* context)
{
    int* ctx = static_cast<int*>(context);
    int saved = ctx[9];
    ctx[9] = 4;
    ObjectNode::CollectResourceFootprint(context);
    if (emitterBlueprint) {
        typedef void (__thiscall *CollectFootprint)(ObjectNodeEmitterBlueprint*, void*);
        CollectFootprint* methods = *reinterpret_cast<CollectFootprint**>(emitterBlueprint);
        methods[11](emitterBlueprint, context);
    }
    ctx[9] = saved;
}
