#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "CScriptEvent.h"


#include "CDataArrays.h"



namespace Orders {
void OrderReceived(CCObject* param_1, unsigned param_2);
}

// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject* param_1, unsigned param_2)
{
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5a;
    ev->creator = param_1->CGameObject_data.Get();
    ev->target = param_2;
    param_1->RunEventScript(ev);
}
