#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace GraphicsStructures
{
class Mesh;
} // namespace GraphicsStructures

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x005554D0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005554D0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Mesh> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x00555670_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00555670
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::SynchSafePointerList()
{
    SynchSafePointerListBase::strongCount = 0;
}
