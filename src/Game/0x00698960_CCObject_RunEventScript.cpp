#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    int size;
    int pad2;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}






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
    std::wstring eventScriptName;
    void RunEventScript(CScriptEvent* ev);
    void DeliverEventScript(CScriptEvent* ev, std::wstring* name);
};

// FUNCTION: 0x00698960
void CCObject::RunEventScript(CScriptEvent* ev)
{
    if (ev->data != 0) {
        std::wstring local;
        if (g_rules != 0) {
            C2DASource* table = g_rules->gdaStore->FindTable(0x72);
            if (table != 0) {
                int id = ev->data->eventId;
                table->GetStringByRowId(id, 0xf333fe09, &local);
            }
        }
        if (local.size == 0) {
            if (ev->data->field40 == 0) {
                local = eventScriptName;
            } else {
                local = *(std::wstring*)ev->data->nameBuf;
            }
        }
        DeliverEventScript(ev, &local);
    }
}
