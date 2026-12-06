#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace GraphicsStructures
{
class ObjectBlueprint;
} // namespace GraphicsStructures

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00567D80_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00567D80
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x00567DD0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00567DD0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
