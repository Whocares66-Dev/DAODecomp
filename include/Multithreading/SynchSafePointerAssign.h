#pragma once
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerListBase.h"

// Copy assignment for the +4 vbptr family, folded to 0x004F4710.
// MaterialObjectInstance needs the assignment without instantiating the shader constructors.
template <class T>
Multithreading::SynchSafePointer<T> &Multithreading::SynchSafePointer<T>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
            target->Remove(this, weak);
        target = other.target;
        weak = other.weak;
        if (target != 0)
            static_cast<const T *>(target)->AddHolder(this, weak);
    }
    return *this;
}
