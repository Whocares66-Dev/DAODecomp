#include "CurrentActionQueue.h"
#include "CCObject.h"

namespace std {
template<> void list<SubAction*>::push_front(SubAction* const&);  // 0x0073CCD0 (out of line)
template<> void list<SubAction*>::push_back(SubAction* const&);   // 0x00698C30 (out of line)
}

// FUNCTION: 0x0073CF20
void CCObject::LinkSubAction(SubAction* subAction, int front)
{
    if (front != 0) {
        currentActionQueue->subActions.push_front(subAction);
        return;
    }
    currentActionQueue->subActions.push_back(subAction);
}
