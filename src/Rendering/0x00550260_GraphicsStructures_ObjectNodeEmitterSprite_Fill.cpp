#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00550260
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Fill()
{
    unk50C = false;
    FillSplats();
    float zero = 0.0f;
    if (opacity > zero) {
        if (unk510 == 0) {
            FillQuadsStandardVertex();
            return;
        }
        if (unk510 == 1) {
            FillQuadsTangentVertex();
            return;
        }
    }
}