#include "PCH/CorePCH.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// From src/Core/0x004F71A0_Multithreading_SynchSafePointer_SynchSafePointer.cpp
// FUNCTION: 0x004F71A0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom
template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, weak);
        }
    }
}
