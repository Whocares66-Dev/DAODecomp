#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "CCObject.h"

// FUNCTION: 0x0073D4D0
void CCObject::AddSubAction(int a, int b, int front, unsigned char c, int d)
{
    CSSubActionHandler* h = g_clientExoApp->aiMaster->subActionHandler;
    SubAction* subAction = (SubAction*)h->pool.New();
    subAction->type = a;
    subAction->data = (CDataArrays*)b;
    subAction->uninterruptible = c;
    subAction->durationMs = d;
    LinkSubAction(subAction, front);
}
