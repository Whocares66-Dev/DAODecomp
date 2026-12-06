#include "PCH/CorePCH.h"
#include "ECBase/ECList.h"

class Command;

// FUNCTION: 0x0071C190
template <> inline __declspec(noinline) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor)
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
    return &defaultValue;
}

extern __declspec(selectany) Command **(ECBase::ECList<Command *>::*const g_emit_ECListCommand_GetNext_0xC)(
    ECBase::ECList<Command *>::Cursor *) = &ECBase::ECList<Command *>::GetNext_0xC;
