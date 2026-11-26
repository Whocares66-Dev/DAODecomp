#include "CurrentActionQueue.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSSubActionHandler.h"

namespace std {
template<> inline __declspec(noinline) pair<list<SubAction*>::iterator, bool>::pair()
    : first(), second() {}
}

__forceinline void ReleaseSubAction(CSSubActionHandler* handler, SubAction* action)
{
    handler->pool.Release((unsigned int*)&action);
}

// FUNCTION: 0x00745B10
void CurrentActionQueue::ReleaseSubActions()
{
    CSSubActionHandler* handler = g_clientExoApp->aiMaster->subActionHandler;
    ECBase::ECList<SubAction*>::Cursor cursor;
    SubAction* elem = *subActions.GetFirst(&cursor);
    while (cursor.second == true) {
        SubAction* next = *subActions.GetNext_0xC(&cursor);
        if (elem != running) {
            subActions.ListRemoveValue(&elem);
            ReleaseSubAction(handler, elem);
            elem = next;
        } else {
            clearedWhileRunning = 1;
        }
    }
}
