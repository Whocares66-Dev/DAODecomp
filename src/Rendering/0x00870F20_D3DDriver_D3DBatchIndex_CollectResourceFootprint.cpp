#include "D3DDriver/D3DBatchIndex.h"

// FUNCTION: 0x00870F20
void D3DDriver::D3DBatchIndex::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    D3DDriver::D3DBatch::CollectResourceFootprint(tally);
    indexStream->CollectResourceFootprint(tally);
}
