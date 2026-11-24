#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054F7F0
Multithreading::SynchSafePointer<GraphicsStructures::Morph>* GraphicsStructures::Object::GetMorphSafePointer()
{
    return &morphRef;
}
