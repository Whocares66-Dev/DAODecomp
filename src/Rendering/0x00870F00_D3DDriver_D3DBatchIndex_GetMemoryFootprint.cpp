#include "D3DDriver/D3DBatchIndex.h"

// FUNCTION: 0x00870F00
void D3DDriver::D3DBatchIndex::GetMemoryFootprint(int* bytes, int* other)
{
    D3DDriver::D3DBatch::GetMemoryFootprint(bytes, other);
    *bytes += 0x10;
}
