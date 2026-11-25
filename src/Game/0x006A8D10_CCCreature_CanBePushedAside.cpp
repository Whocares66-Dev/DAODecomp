// Candidate for 0x006A8D10 CCCreature::CanBePushedAside.

#include "CCObject.h"
#include "CCCreature.h"
#include "Command.h"

// LTCG: the exe knows InPartyByte (0x0069F140) leaves ecx alone; a visible out-of-line body gives the compiler the same knowledge.
__declspec(noinline) bool CCCreature::InPartyByte() { return unkC95; }

// FUNCTION: 0x006A8D10
bool CCCreature::CanBePushedAside()
{
    if (IsControlled() && IsInCombat())
        return false;
    if (InPartyByte())
    {
        Command* cmd = reinterpret_cast<Command*>(GetCurrentCommand());
        if (commandQueue.empty())
        {
            if (cmd != 0 && cmd->type != 0x0e && cmd->type != 0x0d)
                return false;
            return true;
        }
    }
    return false;
}
