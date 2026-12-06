#include "PCH/CorePCH.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// From src/Core/0x00538F30_Multithreading_SynchSafePointer_Release.cpp
// FUNCTION: 0x00538F30 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release
template <> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Release()
{
    GraphicsStructures::Morph *t = target;
    if (t != 0)
    {
        t->Remove((unsigned int)this, weak);
    }
    target = 0;
}
