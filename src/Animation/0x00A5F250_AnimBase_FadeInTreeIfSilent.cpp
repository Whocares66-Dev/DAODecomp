#include "AnimBase.h"


// FUNCTION: 0x00A5F250
void AnimBase::FadeInTreeIfSilent(void* tree, float blend)
{
    float w = GetWeight(tree, 0);
    if (w <= 0.0f) {
        SetWeight(tree, 1.0f, blend, 0);
    }
}
