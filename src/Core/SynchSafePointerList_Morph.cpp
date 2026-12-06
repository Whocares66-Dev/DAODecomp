#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace GraphicsStructures
{
class Morph;
} // namespace GraphicsStructures

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x0056B110_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0056B110
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x0056B340_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0056B340
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Morph> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Morph> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
