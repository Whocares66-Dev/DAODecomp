#include "ECStack.h"

template<class T> T* ECStack<T>::Top(Cursor* cursor)
{
    if (this->empty()) {
        cursor->second = false;
        return &this->unkC;
    }
    cursor->first = this->end();
    --cursor->first;
    cursor->second = true;
    return &*cursor->first;
}

// FUNCTION: 0x00469870 ECStack<int>::Top
template int* ECStack<int>::Top(Cursor* cursor);
