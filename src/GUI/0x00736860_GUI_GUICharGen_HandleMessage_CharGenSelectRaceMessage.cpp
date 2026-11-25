#include "SmartData/Attribute.h"
// Candidate for 0x00736860 GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage.



class CDataArrays {
public:
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
    char pad0[0x20];
    int type20;
    int creator24;
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad1[0x50 - 0x28];
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, CDataArrays* ev);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster1ac;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
// keeps its own GUIPaperdoll: C2118 negative subscript
class GUIPaperdoll {
public:
    void LoadHeadPreset(float preset, bool refresh, bool queue);
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    void RebuildPaperCreature(bool rebuild);
    bool HandleMessage_CharGenSelectRaceMessage(int* msg);
};
}

// FUNCTION: 0x00736860
bool GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage(int* msg)
{
    int creator = -1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* module = g_clientExoApp->GetModule();
        creator = module->attr4.Get();
    }
    if (msg[2] != 0) {
        CDataArrays* ev = new CScriptEvent();
        ev->creator24 = creator;
        ev->SetObject(0, msg[1]);
        ev->type20 = 0x2e;
        ev->SetInteger(0, msg[2]);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster1ac->DeliverNow(creator, creator, 10, ev);
    }
    if (msg[3] != 0) {
        CDataArrays* ev = new CScriptEvent();
        ev->creator24 = creator;
        ev->SetObject(0, msg[1]);
        ev->type20 = 0x2e;
        ev->SetInteger(0, msg[3]);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster1ac->DeliverNow(creator, creator, 10, ev);
    }
    if (msg[4] != 0) {
        RebuildPaperCreature(true);
        if (paperdoll110 != 0) {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}
