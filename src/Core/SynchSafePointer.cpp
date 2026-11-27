#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerBodies.h"

template<> void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph>&);

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void*);

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>& Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader*);

// FUNCTION: 0x004D74A0
template<>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>&
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=(const SynchSafePointer& other)
{
    if (target != other.target) {
        if (target != 0) {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0) {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(const Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>&);

// FUNCTION: 0x0054EB00 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph>&);
