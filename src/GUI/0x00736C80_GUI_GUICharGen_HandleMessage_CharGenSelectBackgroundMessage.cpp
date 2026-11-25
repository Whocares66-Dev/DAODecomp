#include "SmartData/Attribute.h"
class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int index, void* obj);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type20;
    void* creator24;
    int target28;
    char pad2c[0x24];
};

namespace Messages {
class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, CDataArrays* d);
};
}
typedef Messages::AIMaster AIMaster;

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster1ac;
};
extern CClientExoApp* g_clientExoApp;

namespace GUI {
// keeps its own GUIPaperdoll: C2039 'LoadHeadPreset' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void LoadHeadPreset(float preset, bool refresh, bool queue);
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    void RebuildPaperCreature(int x);
    bool HandleMessage_CharGenSelectBackgroundMessage(int* msg);
};
}

// FUNCTION: 0x00736C80
bool GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage(int* msg)
{
    void* pvVar5 = (void*)-1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        pvVar5 = m->field4.Get();
    }
    CScriptEvent* ev = 0;
    if (msg[2] != 0) {
        ev = new CScriptEvent();
        ev->creator24 = pvVar5;
        ev->SetObject(0, (void*)msg[1]);
        ev->type20 = 0x37;
        ev->SetInteger(0, msg[2]);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster1ac->DeliverNow(pvVar5, pvVar5, 10, ev);
    }
    if (msg[3] != 0) {
        ev = new CScriptEvent();
        ev->creator24 = pvVar5;
        ev->SetObject(0, (void*)msg[1]);
        ev->type20 = 0x37;
        ev->SetInteger(0, msg[3]);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster1ac->DeliverNow(pvVar5, pvVar5, 10, ev);
    }
    if (msg[4] != 0) {
        RebuildPaperCreature(3);
        if (paperdoll110 != 0) {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}
