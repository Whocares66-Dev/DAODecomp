#include "GFxGradientImageResourceCreator.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxStyles.h"

// From src/ThirdParty_Scaleform/0x009D02F0_FUN_009D02F0.cpp
// FUNCTION: 0x009D02F0
bool GFxGradientImageResourceCreator::CreateResource(DataHandle param1, GFxResourceBindData *param2,
                                                     GFxLoadStates *loadContext) const
{
    GFxImageResource *result =
        ((GFxGradientData *)param1)
            ->CreateImageResource(loadContext->GetLib(), loadContext->pBindStates->pGradientParams,
                                  loadContext->pBindStates->pImageCreator, loadContext->GetRenderConfig(),
                                  loadContext->GetLog(), loadContext->IsThreadedLoading());
    param2->pResource = *result;
    return result != 0;
}

// Materialize the class metadata for the consolidation check.
namespace
{
GFxGradientImageResourceCreator gradientImageResourceCreator;
}
