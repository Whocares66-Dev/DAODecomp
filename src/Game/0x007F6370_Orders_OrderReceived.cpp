#include "CScriptEvent.h"
namespace SmartData {
class Attribute {
public:
    unsigned Get();
    int pad[1];
};
}

#include "CDataArrays.h"


class CCObject {
public:
    char pad0[4];
    SmartData::Attribute attr;
    void RunEventScript(CScriptEvent*& ev);
};

namespace Orders {
void OrderReceived(CCObject* param_1, unsigned param_2);
}

// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject* param_1, unsigned param_2)
{
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5a;
    ev->creator = param_1->attr.Get();
    ev->target = param_2;
    param_1->RunEventScript(ev);
}
