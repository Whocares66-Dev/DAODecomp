// Candidate for 0x0073D320 CCObject::StepCommands.

#include <ostream>
namespace std
{
template <> wostream &operator<< <wchar_t, char_traits<wchar_t> >(wostream &, const char *); // 0x00520660 (out of line)
}
#include "WideStringStream.h"
#include "CurrentActionQueue.h"
#include "ObjectTimer.h"
#include "Command.h"
#include "CCObject.h"

// Defined here: the original keeps ecx across the call (it knows the callee
// leaves it alone).
__declspec(noinline) int CCObject::GetCurrentCommandType()
{
    Command *cur = currentActionQueue->command;
    if (cur != 0)
    {
        return cur->type;
    }
    return 0;
}

// FUNCTION: 0x0073D320
void CCObject::StepCommands(int p1, int p2)
{
    if (!active)
        return;
    if (currentActionQueue->subActions.empty())
    {
        if (GetCurrentCommandType() != 0)
            ClearCurrentCommand(1, 1, 1, 0);
        if (commandQueue.empty())
            return;
        StartNextCommand();
    }
    int dt = objectTimer->unk8;
    int r = RunCurrentCommand(p1, p2, dt);
    if (r != 1 && r != 0)
    {
        WideStringStream ss;
        int t = GetCurrentCommandType();
        std::operator<<(ss.stream, "Action Failed, Clearing Current Command: ") << (unsigned long)t;
        DebugTraceByTag(0x20, tagText, ss.str());
        ClearCurrentCommand(r, 1, 1, 0);
    }
}
