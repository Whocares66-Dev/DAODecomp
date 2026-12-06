#include "PCH/CorePCH.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Animation
{
class AnimationTree;
} // namespace Animation

// the exe calls empty out of line (0x0086BEE0, one folded body)
template __declspec(noinline) bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// From
// src/Core/0x00812F20_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F20
template <> Multithreading::SynchSafePointerList<Animation::AnimationTree>::SynchSafePointerList()
{
    strongCount = 0;
}

// From
// src/Core/0x00812F70_Multithreading_SynchSafePointerList_SynchSafePointerList.cpp
// FUNCTION: 0x00812F70
template <> Multithreading::SynchSafePointerList<Animation::AnimationTree>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Animation::AnimationTree> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        Multithreading::SynchSafePointer<void> **p = &v->Back();
        ((Multithreading::SynchSafePointer<Animation::AnimationTree> *)*p)->operator=(0);
        v = &self->holders;
    }
}
