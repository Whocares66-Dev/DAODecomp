#pragma once
#include "ECBase/ECList.h"

// A stack on the engine list: the top is the list's last element.
template <class T> class ECStack : public ECBase::ECList<T>
{
  public:
    typedef typename ECBase::ECList<T>::Cursor Cursor;

    // Points the cursor at the top element and returns it; on an empty stack the
    // cursor is marked invalid and the list's fallback element is returned
    // (0x00469870).
    T *Top(Cursor *cursor);
};

template <class T> __declspec(noinline) T *ECStack<T>::Top(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->defaultValue;
    }
    cursor->first = this->end();
    --cursor->first;
    cursor->second = true;
    return &*cursor->first;
}
