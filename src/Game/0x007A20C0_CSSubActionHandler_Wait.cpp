// The shared header names the integer accessor GetFlag; this call targets GetInteger.
#define GetFlag GetInteger
#include "SubAction.h"
#undef GetFlag

class CCObject {
public:
    int ForScript_IsDead();
};

class CSSubActionHandler {
public:
    int Wait(void *subAction, void *owner);
};

// FUNCTION: 0x007A20C0
int CSSubActionHandler::Wait(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    int v = sa->data->GetInteger(0);
    if (sa->durationMs == 0) {
        sa->durationMs = v;
    }
    if (owner != 0) {
        CCObject *obj = (CCObject *)owner;
        if (obj->ForScript_IsDead() != 1) {
            int remaining = reinterpret_cast<int (__thiscall *)(void *, SubAction *)>(&SubAction::RemainingMs)(this, sa);
            return remaining <= 0;
        }
    }
    return -1;
}
