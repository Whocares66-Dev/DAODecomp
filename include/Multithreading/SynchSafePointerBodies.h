#pragma once
// SynchSafePointer<T>'s member bodies. They are out of line in the exe: one
// copy per target type, folded by the linker per family of the target's vbptr
// offset (+4: 0x00534A70, 0x004F71A0, 0x004FA0E0, 0x00572810, 0x00538F30;
// +0x30: 0x004D7420, 0x004D7450, 0x004D7310, 0x004FD430, 0x004FD450,
// 0x004FD610). Every call to them in the exe is a call, so callers see only
// SynchSafePointer.h's declarations; the units that instantiate a family
// include these bodies with a complete target type. Each reaches the target's
// SynchSafePointerListBase through the target (its virtual base).
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"

namespace Multithreading
{

template <class T> SynchSafePointer<T>::SynchSafePointer(void *object)
{
    target = static_cast<T *>(object);
    weak = false;
    if (target != 0)
        target->AddHolder(this, false);
}

template <class T> void SynchSafePointer<T>::CopyFrom(const SynchSafePointer &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
            target->AddHolder(this, weak);
    }
}

template <class T> void SynchSafePointer<T>::Release()
{
    T *t = target;
    if (t != 0)
        t->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

template <class T> SynchSafePointer<T>::~SynchSafePointer()
{
    T *t = target;
    if (t != 0)
        t->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

template <class T> void SynchSafePointer<T>::MakeWeak()
{
    if (!weak)
    {
        weak = true;
        if (target != 0)
            target->ReleaseStrong();
    }
}

template <class T> SynchSafePointer<T> &SynchSafePointer<T>::operator=(T *object)
{
    if (target != object)
    {
        if (target != 0)
            target->RemoveHolder((unsigned int)this, weak);
        target = object;
        weak = false;
        if (object != 0)
            object->AddHolder(this, false);
    }
    return *this;
}

// the address library names this body MakeStrong in the +0x30 family
// (0x004FD450) and in the +4 family (0x00572810; renamed from CommitReference,
// the instructions are the same)
template <class T> void SynchSafePointer<T>::MakeStrong()
{
    if (weak == true)
    {
        T *t = target;
        weak = false;
        if (t != 0)
            t->AcquireStrong();
    }
}

} // namespace Multithreading
