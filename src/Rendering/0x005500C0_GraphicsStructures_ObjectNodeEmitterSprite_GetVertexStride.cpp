#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x005500C0
template<>
int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexStride()
{
    int stride = 0;
    switch (unk510) {
    case 0:
        stride = 0x20;
        break;
    case 1:
        stride = 0x44;
        break;
    }
    return stride;
}