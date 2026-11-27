#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"


// FUNCTION: 0x00584A50
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524) {
        unsigned int end = *(volatile unsigned int*)&unk524;
        do {
            index = NextRingIndex(index);
        } while (index != end);
    }
    unk520 = 0;
    unk524 = 0;
}
