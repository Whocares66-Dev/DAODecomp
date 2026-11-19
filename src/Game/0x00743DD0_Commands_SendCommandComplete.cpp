class CCCreature;
class CScriptEvent;

namespace SmartData {
class Attribute {
public:
    unsigned Get();
};
}

class CDataArrays {
public:
    int GetObject(unsigned int index);
    int GetInteger(unsigned int index);
    void SetObject(unsigned int index, int value);
    void SetInteger(unsigned int index, int value);
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[2];
    unsigned char b2;          // +2
    CDataArrays* integers;     // +4
    char pad1[0x18];
    int type;                  // +0x20
    int creator;               // +0x24
    char pad2[0x50 - 0x28];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    int PathBlocker();
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    SmartData::Attribute attr;     // +4
    void RunEventScript(CScriptEvent** ev);
};

class Commands {
public:
    char pad0[0x4c];
    int unk4C;
    int unk50;
    void SendCommandComplete(CScriptEvent* param_1, CCObject* param_2);
};

// FUNCTION: 0x00743DD0
void Commands::SendCommandComplete(CScriptEvent* param_1, CCObject* param_2)
{
    if (param_2 != 0) {
        SmartData::Attribute* attr = &param_2->attr;
        unsigned creator = attr->Get();
        CScriptEvent* src = param_1;
        CDataArrays* integers = src->integers;
        int obj = -1;
        if (integers != 0) {
            obj = integers->GetObject(0);
        }
        param_1 = new CScriptEvent();
        param_1->type = 0x24;
        param_1->creator = creator;
        ((CDataArrays*)param_1)->SetObject(0, creator);
        ((CDataArrays*)param_1)->SetObject(1, obj);
        ((CDataArrays*)param_1)->SetInteger(0, src->b2);
        ((CDataArrays*)param_1)->SetInteger(1, unk50);
        if (src->b2 == 0x19) {
            ((CDataArrays*)param_1)->SetInteger(2, integers->GetInteger(0));
        }
        if (unk50 == -9) {
            CCCreature* c = param_2->GetCreature();
            if (c != 0) {
                ((CDataArrays*)param_1)->SetObject(2, c->PathBlocker());
            }
        }
        if (unk4C == 1) {
            param_2->RunEventScript(&param_1);
        } else {
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr->Get(), attr->Get(), 10, (int)param_1);
        }
    }
}
