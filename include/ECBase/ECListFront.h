#pragma once
#include "ECBase/ECList.h"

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
