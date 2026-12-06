#include "PCH/CorePCH.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerBodies.h"

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release();
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::~SynchSafePointer();

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void *);
// The pixel shader shares the +0x30 SynchSafePointerList layout (vbtable 0x00AF40C8).
template Multithreading::SynchSafePointer<Graphics::MaterialPixelShader>::SynchSafePointer(void *);

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader *);

// FUNCTION: 0x004D74A0
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

template <>
Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialPixelShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}
