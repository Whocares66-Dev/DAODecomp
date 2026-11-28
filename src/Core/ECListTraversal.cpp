#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

class Command;

// FUNCTION: 0x00406030
template <> ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &unkC;
}

// FUNCTION: 0x006AD400
template <> Command **ECBase::ECList<Command *>::GetPrev(Cursor *cursor)
{
    if (cursor->second)
    {
        if (cursor->first == begin())
        {
            cursor->second = false;
        }
        else
        {
            return &*--cursor->first;
        }
    }
    return &unkC;
}

// FUNCTION: 0x0071C190
template <> Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &unkC;
}
