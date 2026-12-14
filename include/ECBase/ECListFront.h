#pragma once
#include "ECBase/ECList.h"

// The cursor for object IDs and input indices is constructed out of line at 0x005389F0.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

namespace ECBase
{
template <class T> inline T &CurrentListValue(ECList<T> &list, const typename ECList<T>::Cursor &cursor)
{
    if (cursor.second)
        return *cursor.first;
    return list.defaultValue;
}
} // namespace ECBase

// GOG 0x00697BF0. The list's cursor constructor and GetFirst are both out of line.
template <class T> T &ECBase::ECList<T>::front()
{
    Cursor cursor;
    return *GetFirst(&cursor);
}
