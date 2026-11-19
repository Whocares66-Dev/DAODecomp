// Candidate for 0x007FCF60 GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage.

namespace SmartData {
class Attribute {
public:
    int unk0;
    int Get();
};
}

class CCModule {
public:
    int pad0;
    SmartData::Attribute attr4;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    void* aiMaster;
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, void* ev);
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int a, int b);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    int creator;
    char pad1[0x50 - 0x28];
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICharGenBase {
public:
    bool HandleMessage_AutoLevelUpMessage(int* message);
};
}

// FUNCTION: 0x007FCF60
bool GUI::GUICharGenBase::HandleMessage_AutoLevelUpMessage(int* message)
{
    CCModule* mod = g_clientExoApp->GetModule();
    int creator = mod->attr4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->creator = creator;
    ev->SetObject(0, message[1]);
    ev->type = 0x38;
    AIMaster* ai = (AIMaster*)g_clientExoApp->aiMaster;
    ai->DeliverNow(creator, creator, 10, ev);
    return true;
}
