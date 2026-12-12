#pragma once
// SynchSafePointer<T>'s member bodies. They are out of line in the exe: one
// copy per target type, folded by the linker per family of the target's vbptr
// offset (+4: 0x00534A70, 0x004F71A0, 0x004FA0E0, 0x00572810, 0x00538F30;
// +0x30: 0x004D7420, 0x004D7450, 0x004D74A0, 0x004D7310, 0x004FD430,
// 0x004FD450, 0x004FD610). Each target reaches its holder list through a virtual base.
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"

namespace Multithreading
{

// The +4 family calls the const AddHolder (0x004F45B0) and Remove (0x00538C90).
// MaterialShaderPointer.h specializes these operations for the two shader types.
template <class T> static inline void RegisterHolder(T *object, SynchSafePointer<T> *holder, bool weak)
{
    static_cast<const T *>(object)->AddHolder(holder, weak);
}

template <class T> static inline void UnregisterHolder(T *object, SynchSafePointer<T> *holder, bool weak)
{
    object->Remove(holder, weak);
}

template <class T> SynchSafePointer<T>::SynchSafePointer(T *object)
{
    target = object;
    weak = false;
    if (target != 0)
        RegisterHolder(target, this, false);
}

template <class T> void SynchSafePointer<T>::CopyFrom(const SynchSafePointer &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
            RegisterHolder(target, this, weak);
    }
}

template <class T> void SynchSafePointer<T>::Release()
{
    T *t = target;
    if (t != 0)
        UnregisterHolder(t, this, weak);
    target = 0;
}

template <class T> SynchSafePointer<T>::~SynchSafePointer()
{
    T *t = target;
    if (t != 0)
        UnregisterHolder(t, this, weak);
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
            UnregisterHolder(target, this, weak);
        target = object;
        weak = false;
        if (object != 0)
            RegisterHolder(object, this, false);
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
