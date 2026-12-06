#include "PCH/CorePCH.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x00458420 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(GraphicsStructures::Morph *object)
{
    if (target != object)
    {
        if (target != 0)
        {
            target->Remove((unsigned int)this, weak);
        }
        target = object;
        weak = false;
        if (object != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(object)->AddHolder(this, false);
        }
    }
    return *this;
}
