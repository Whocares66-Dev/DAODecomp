#include "D3DDriver/D3DBatch.h"

// FUNCTION: 0x00870A40
void D3DDriver::D3DBatch::GetMemoryFootprint(int* bytes, int* other)
{
    if (vertexDeclaration != 0) {
        vertexDeclaration->GetMemoryFootprint(bytes, other);
    }
    *bytes = *bytes + 0x6c;
    int total = *bytes;
    int n = vertexStreams.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamNumbers.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamOffsets.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamStrides.InlineSize();
    *bytes = total + n * 4 - 0x6c;
}
