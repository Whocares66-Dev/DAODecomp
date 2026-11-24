#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"

// FUNCTION: 0x00874A30
void D3DDriver::D3DTexture2D::BindToStageIfValid(int stage)
{
    if (stage >= 0) {
        stateCache->SetTexture(stage, GetBaseTexture(), false);
    }
}
