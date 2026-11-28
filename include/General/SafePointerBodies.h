#pragma once
// General::SafePointer<T>'s member bodies (see General/SafePointer.h). Out of
// line in the exe; the units that instantiate them include these with a
// complete T (a General::SafePointerList<T> at offset 0).
#include "General/SafePointer.h"
#include "General/SafePointerList.h"

namespace General
{

template <class T> SafePointer<T>::SafePointer(T *p)
{
    target = p;
    weak = 0;
    if (p != 0)
        p->AddReference(this, 0);
}

template <class T> SafePointer<T>::SafePointer(const SafePointer &other)
{
    if (this != &other)
    {
        weak = other.weak;
        T *t = other.target;
        target = t;
        if (t != 0)
            t->AddReference(this, weak);
    }
}

template <class T> SafePointer<T> &SafePointer<T>::operator=(const SafePointer &other)
{
    if (&other != this)
    {
        if (target != 0)
            target->RemoveReference(this, weak);
        weak = other.weak;
        T *t = other.target;
        target = t;
        if (t != 0)
            t->AddReference(this, weak);
    }
    return *this;
}

template <class T> SafePointer<T> &SafePointer<T>::operator=(T *p)
{
    if (target != 0)
        target->RemoveReference(this, weak);
    target = p;
    weak = 0;
    if (p != 0)
        p->AddReference(this, 0);
    return *this;
}

template <class T> void SafePointer<T>::Reset()
{
    if (target != 0)
        target->RemoveReference(this, weak);
    target = 0;
}

template <class T> void SafePointer<T>::MakeWeak()
{
    if (weak == 0)
    {
        weak = 1;
        if (target != 0)
            target->ReleaseStrongReference();
    }
}

} // namespace General
