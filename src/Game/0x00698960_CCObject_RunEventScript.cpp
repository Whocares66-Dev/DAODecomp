#include "CCObject.h"
#include "CScriptEvent.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

extern CRules* g_rules;

// FUNCTION: 0x00698960
void CCObject::RunEventScript(CScriptEvent*& ev)
{
    if (ev != 0) {
        ECBase::ECString local;
        if (g_rules != 0) {
            C2DASource* table = g_rules->gdaStore->FindTable(0x72);
            if (table != 0) {
                int id = ev->type;
                table->GetStringByRowId(id, 0xf333fe09, &local);
            }
        }
        if (local.size() == 0) {
            if (ev->ownScript.size() == 0) {
                local = eventScriptName;
            } else {
                local = ev->ownScript;
            }
        }
        DeliverEventScript(ev, &local);
    }
}
