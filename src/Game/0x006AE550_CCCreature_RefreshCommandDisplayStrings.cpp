#include "CCCreature.h"
#include "Command.h"

// out of line in the exe (std::list<unsigned int>::front 0x00697BF0, called at 0x006AE647)
template<> std::list<Command*>::reference std::list<Command*>::front();

// FUNCTION: 0x006AE550
void CCCreature::RefreshCommandDisplayStrings()
{
    Command* cmd = (Command*)GetCurrentCommand();
    if (cmd) {
        currentAction.Set(cmd->GetDisplayName());
        currentActionIcon.Set(cmd->GetIconName());
    } else {
        currentAction.Set(LocString());
        currentActionIcon.Set(ECBase::ECString());
    }
    Core::ListQueue<Command*>* queue = &commandQueue;
    if (queue->size() && queue->front()) {
        cmd = queue->front();
        if (cmd) {
            pendingAction.Set(cmd->GetDisplayName());
            pendingActionIcon.Set(cmd->GetIconName());
        } else {
            pendingAction.Set(LocString());
            pendingActionIcon.Set(ECBase::ECString());
        }
    } else {
        pendingAction.Set(LocString());
        pendingActionIcon.Set(ECBase::ECString());
    }
}
