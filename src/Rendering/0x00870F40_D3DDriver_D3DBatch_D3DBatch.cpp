#include "D3DDriver/D3DBatch.h"

// FUNCTION: 0x00870F40
D3DDriver::D3DBatch::~D3DBatch()
{
    delete vertexDeclaration;
}
