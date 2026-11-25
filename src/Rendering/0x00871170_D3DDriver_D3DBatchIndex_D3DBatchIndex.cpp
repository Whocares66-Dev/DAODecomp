#include "D3DDriver/D3DBatchIndex.h"

// FUNCTION: 0x00871170
D3DDriver::D3DBatchIndex::D3DBatchIndex(int typeTag, unsigned primitiveCount, unsigned primitiveType, unsigned firstVertex, unsigned vertexCount, unsigned startIndex, unsigned minVertexIndex, D3DVertexDeclaration* declaration)
    : D3DBatch(typeTag, primitiveCount, primitiveType, firstVertex, declaration, true)
{
    this->minVertexIndex = minVertexIndex;
    this->startIndex = startIndex;
    this->vertexCount = vertexCount;
}
