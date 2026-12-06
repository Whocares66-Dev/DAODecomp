#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class MaterialState;
} // namespace Graphics

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x004FA600_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FA600
template <> Multithreading::SynchSafePointerList<Graphics::MaterialState>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x004FA7A0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x004FA7A0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialState>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialState> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialState> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
