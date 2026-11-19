#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute unk4;
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetObject(int index, void* value);
    void SetInteger(int index, int value);
    int pad[7];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad[0x50 - 0x28];
};

namespace GUI {
}
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_CharGenStartMessage(int* msg);
};
}

// FUNCTION: 0x00736680
bool GUI::GUICharGen::HandleMessage_CharGenStartMessage(int* msg)
{
    if (paperdoll110 != 0) {
        paperdoll110->RefreshSourceCreature();
    }
    void* attr = (void*)0xffffffff;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        attr = m->unk4.Get();
    }
    CScriptEvent* ev = new CScriptEvent();
    ev->unk24 = attr;
    ev->SetObject(0, (void*)msg[1]);
    ev->unk20 = 0x2c;
    ev->SetInteger(0, msg[2]);
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    return true;
}
