#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class MaterialObject;
} // namespace Graphics

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00500D30_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00500D30
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialObject> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::MaterialObject> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}

// From
// src/Core/0x005014C0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x005014C0
template <> Multithreading::SynchSafePointerList<Graphics::MaterialObject>::SynchSafePointerList()
{
    strongCount = 0;
}
