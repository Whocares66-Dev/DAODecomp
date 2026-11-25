#include "Command.h"
#include "CurrentActionQueue.h"
#include "CCObject.h"

typedef ECBase::ECList<Command*>::Cursor CommandCursor;
template<> CommandCursor::pair();  // 0x005389F0 (out of line)

// Defined here: the original keeps dl across the call (it knows the callee leaves edx alone).
__declspec(noinline) int CCObject::GetCurrentCommandType()
{
    Command* cur = currentActionQueue->command;
    if (cur != 0) {
        return cur->type;
    }
    return 0;
}

// FUNCTION: 0x0073C650
unsigned char CCObject::HasCommandOfType(int type)
{
    bool found = true;
    if (GetCurrentCommandType() != type) {
        found = false;
        CommandCursor it;
        Command* node = *commandQueue.GetFirst(&it);
        while (node) {
            if (node->type == type) { found = true; break; }
            node = *commandQueue.GetNext_0xC(&it);
        }
    }
    return found;
}
