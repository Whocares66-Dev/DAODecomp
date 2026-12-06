#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class Texture;
} // namespace Graphics

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x0053C0C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0053C0C0
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// From
// src/Core/0x0053C110_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x0053C110
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Texture> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::Texture> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// FUNCTION: 0x004FA180 ECBase::ECDynArray<Multithreading::SynchSafePointer<void>* >::Back
