#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"







extern CRules* g_rules;

class CScriptEventData {
public:
    int pad0[8];
    int eventId;
    int pad1[2];
    int nameBuf[5];
    int field40;
};

class CScriptEvent {
public:
    CScriptEventData* data;
};

class CCObject {
public:
    int pad0[0x9B];
    ECBase::ECString eventScriptName;
    void RunEventScript(CScriptEvent* ev);
    void DeliverEventScript(CScriptEvent* ev, ECBase::ECString* name);
};

// FUNCTION: 0x00698960
void CCObject::RunEventScript(CScriptEvent* ev)
{
    if (ev->data != 0) {
        ECBase::ECString local;
        if (g_rules != 0) {
            C2DASource* table = g_rules->gdaStore->FindTable(0x72);
            if (table != 0) {
                int id = ev->data->eventId;
                table->GetStringByRowId(id, 0xf333fe09, &local);
            }
        }
        if (local.size() == 0) {
            if (ev->data->field40 == 0) {
                local = eventScriptName;
            } else {
                local = *(ECBase::ECString*)ev->data->nameBuf;
            }
        }
        DeliverEventScript(ev, &local);
    }
}
