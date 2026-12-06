#include "PCH/CorePCH.h"
#include "ECBase/ECList.h"

class Command;

// FUNCTION: 0x006AD400
template <> inline __declspec(noinline) Command **ECBase::ECList<Command *>::GetPrev(Cursor *cursor)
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
    return &defaultValue;
}

extern __declspec(selectany) Command **(ECBase::ECList<Command *>::*const g_emit_ECListCommand_GetPrev)(
    ECBase::ECList<Command *>::Cursor *) = &ECBase::ECList<Command *>::GetPrev;
