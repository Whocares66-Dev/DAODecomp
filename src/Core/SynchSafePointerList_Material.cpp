#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class Material;
} // namespace Graphics

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00503670_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00503670
template <> Multithreading::SynchSafePointerList<Graphics::Material>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x005036C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005036C0
template <> Multithreading::SynchSafePointerList<Graphics::Material>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Material> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::Material> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
