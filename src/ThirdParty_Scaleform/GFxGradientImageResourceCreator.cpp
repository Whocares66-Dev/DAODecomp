#include "GFxGradientImageResourceCreator.h"

// From src/ThirdParty_Scaleform/0x009D02F0_FUN_009D02F0.cpp
// FUNCTION: 0x009D02F0
bool GFxGradientImageResourceCreator::CreateResource(DataHandle param1, GFxResourceBindData *param2,
                                                     GFxLoadStates *loadContext) const
{
    CreatorArgs *args = reinterpret_cast<CreatorArgs *>(loadContext);
    int ready;
    if (args->unk44 == 0 && args->unk20 == 0)
        ready = 0;
    else
        ready = 1;
    void *x14 = (void *)args->unk14;
    void *object = (void *)args->unk10;
    void *x28 = (void *)args->unk28;
    void *x18 = ((Nested *)object)->unk18;
    void *x20 = (void *)((Nested *)object)->unk20;
    void *x38 = (void *)args->unk38;
    void *result = ((Creator *)param1)->FUN_009D0190(x38, (int)x20, x18, x28, x14, ready);
    void **slot = (void **)param2;
    if (*slot)
        ((GFxResource *)*slot)->Release();
    *slot = result;
    return result != 0;
}

// Materialize the class metadata for the consolidation check.
namespace
{
GFxGradientImageResourceCreator gradientImageResourceCreator;
}
