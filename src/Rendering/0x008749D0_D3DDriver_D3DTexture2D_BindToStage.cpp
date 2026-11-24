#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"

// FUNCTION: 0x008749D0
void D3DDriver::D3DTexture2D::BindToStage(int stage)
{
    stateCache->SetTexture(stage, GetBaseTexture(), false);
}
