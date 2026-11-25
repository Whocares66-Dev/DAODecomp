// Candidate for 0x0073C5F0 CCObject::GetCurrentCommand.

#include "CurrentActionQueue.h"
#include "CCObject.h"

// FUNCTION: 0x0073C5F0
Command* CCObject::GetCurrentCommand()
{
    return this->currentActionQueue->command;
}
