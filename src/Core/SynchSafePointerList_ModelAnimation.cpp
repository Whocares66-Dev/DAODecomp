#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Animation
{
class ModelAnimation;
} // namespace Animation

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00816660_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00816660
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x008166B0_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x008166B0
template <> Multithreading::SynchSafePointerList<Animation::ModelAnimation>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Animation::ModelAnimation> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Animation::ModelAnimation> *)v->Back())->operator=(0);
        v = &self->holders;
    }
}
