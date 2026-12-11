#pragma once
#include "ECBase/ECList.h"

// GOG 0x00697BF0. The list's cursor constructor and GetFirst are both out of line.
template <class T> T &ECBase::ECList<T>::front()
{
    Cursor cursor;
    return *GetFirst(&cursor);
}
