#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// FUNCTION: 0x00586090
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint* obj = static_cast<ObjectNodeEmitterBlueprint*>(blueprint->vf80());
    if (obj != 0) {
        float v;
        if (obj->unk203 != 0) {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        } else {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}
