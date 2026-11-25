// Candidate for 0x0053DC90 GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer.

#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"




// FUNCTION: 0x0053DC90
bool GraphicsStructures::ObjectNodeEmitter::UnlockSplatBuffer()
{
    return splatObject->vertexPool->Unlock();
}
