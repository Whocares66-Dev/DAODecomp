// Candidate for 0x0073C5F0 CCObject::GetCurrentCommand. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CurrentActionQueue {
public:
    int firstCommand;
};

#include "CCObject.h"

// FUNCTION: 0x0073C5F0
int CCObject::GetCurrentCommand()
{
    return this->currentActionQueue->firstCommand;
}
