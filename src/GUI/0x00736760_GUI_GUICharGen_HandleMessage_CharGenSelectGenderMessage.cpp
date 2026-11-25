#include "SmartData/Attribute.h"
class CDataArrays {
public:
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
    char pad0[0x20];
    int unk20;
    int unk24;
    char pad1[0x28];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, CDataArrays* ev);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};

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
    void RebuildPaperCreature(int flag);
    bool HandleMessage_CharGenSelectGenderMessage(int* msg);
};

}

// FUNCTION: 0x00736760
bool GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage(int* msg)
{
    int value = -1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        value = m->field4.Get();
    }
    CDataArrays* ev = new CScriptEvent();
    ev->unk24 = value;
    ev->SetObject(0, msg[1]);
    ev->unk20 = 0x36;
    ev->SetInteger(0, msg[3]);
    g_clientExoApp->aiMaster1ac->DeliverNow(value, value, 10, ev);
    if (msg[4] != 0) {
        RebuildPaperCreature(0);
        if (paperdoll110 != 0) {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}
