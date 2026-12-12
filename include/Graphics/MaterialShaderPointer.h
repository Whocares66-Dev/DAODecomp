#pragma once
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerListOps.h"
#include "Multithreading/SynchSafePointerBodies.h"

// The two shader types fold to 0x004D74A0. Their virtual base is reached via
// +0x30 and the calls go to RemoveHolder (0x004D7220) and AddHolder (0x004D7360).

namespace Multithreading
{
template <>
inline void RegisterHolder(Graphics::MaterialVertexShader *object,
                           SynchSafePointer<Graphics::MaterialVertexShader> *holder, bool weak)
{
    object->AddHolder(holder, weak);
}

template <>
inline void UnregisterHolder(Graphics::MaterialVertexShader *object,
                             SynchSafePointer<Graphics::MaterialVertexShader> *holder, bool weak)
{
    object->RemoveHolder(holder, weak);
}

template <>
inline void RegisterHolder(Graphics::MaterialPixelShader *object,
                           SynchSafePointer<Graphics::MaterialPixelShader> *holder, bool weak)
{
    object->AddHolder(holder, weak);
}

template <>
inline void UnregisterHolder(Graphics::MaterialPixelShader *object,
                             SynchSafePointer<Graphics::MaterialPixelShader> *holder, bool weak)
{
    object->RemoveHolder(holder, weak);
}

template <class T>
static inline SynchSafePointer<T> &AssignShader(SynchSafePointer<T> *holder, const SynchSafePointer<T> &other)
{
    if (holder->target != other.target)
    {
        if (holder->target != 0)
            UnregisterHolder(holder->target, holder, holder->weak);
        holder->target = other.target;
        holder->weak = other.weak;
        if (holder->target != 0)
            RegisterHolder(holder->target, holder, holder->weak);
    }
    return *holder;
}

template <>
inline __declspec(noinline) SynchSafePointer<Graphics::MaterialVertexShader> &SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(const SynchSafePointer &other)
{
    return AssignShader(this, other);
}

template <>
inline __declspec(noinline) SynchSafePointer<Graphics::MaterialPixelShader> &SynchSafePointer<
    Graphics::MaterialPixelShader>::operator=(const SynchSafePointer &other)
{
    return AssignShader(this, other);
}

} // namespace Multithreading
