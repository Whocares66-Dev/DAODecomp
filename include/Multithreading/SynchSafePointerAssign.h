#pragma once
#include "Multithreading/SynchSafePointerRegistration.h"

// Copy assignment folds to 0x004F4710 for the +4 family and 0x004D74A0 for shaders.
// MaterialObjectInstance needs the assignment without instantiating the shader constructors.
template <class T>
Multithreading::SynchSafePointer<T> &Multithreading::SynchSafePointer<T>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
            UnregisterHolder(target, this, weak);
        target = other.target;
        weak = other.weak;
        if (target != 0)
            RegisterHolder(target, this, weak);
    }
    return *this;
}
