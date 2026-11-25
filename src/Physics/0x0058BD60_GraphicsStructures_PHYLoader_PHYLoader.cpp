#include "GraphicsStructures/PHYLoader.h"

// FUNCTION: 0x0058BD60
GraphicsStructures::PHYLoader::PHYLoader(Multithreading::SynchSafePointer<int> safePointer)
    : part(0), sync(safePointer)
{
}