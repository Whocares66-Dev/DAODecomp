// Candidate for 0x007098C0 GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage

#include <windows.h>

namespace SmartData {
class Attribute {
public:
    unsigned Get();
};
}

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute field_0x4;
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int idx, void* value);
    void SetInteger(int idx, int value);
    void SetString(int idx, void* value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    int creator;
    int target;
    char pad1[0x50 - 0x2c];
};

class CClientExoApp {
public:
    CCModule* GetModule();
    int GetControlledCreatureId();
    char pad0[0x158];
    void* guiSystem;
    char pad1[0x1ac - 0x15c];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};

bool Send(void* param_1, void* param_2);
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage() {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};

class IncomingMessage {
public:
    void* vf;
    int unk4;
    int unk8;
    void* unkC;
};

class GUIPopupLayer {
public:
    bool HandleMessage_ScriptDialogResultMessage(IncomingMessage* param_1);
    char pad0[0x108];
    Stub sub108;
};
}

// FUNCTION: 0x007098C0
bool GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage(IncomingMessage* param_1)
{
    bool result = false;
    CCModule* mod = g_clientExoApp->GetModule();
    if (mod != 0) {
    unsigned attr = mod->field_0x4.Get();
    int creature = g_clientExoApp->GetControlledCreatureId();
    CScriptEvent* ev = 0;
    ev = new CScriptEvent();
    ev->creator = creature;
    ev->SetObject(0, param_1->unkC);
    ev->type = 0x4c;
    ev->SetInteger(0, param_1->unk4);
    ev->SetInteger(1, param_1->unk8);
    void* s = this->sub108.GetAddress_0xC();
    ev->SetString(0, s);
    g_clientExoApp->aiMaster->DeliverNow((void*)attr, (void*)attr, 10, ev);
    void* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, gs);
    }
    result = true;
    }
    return result;
}
