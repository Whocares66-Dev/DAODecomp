#include "SmartData/Attribute.h"
// Candidate for 0x00733DD0 GUI::GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage.



class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CCModule {
public:
    int pad0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    char pad0[0x20];
    int unk20;
    void* unk24;
    void SetObject(int index, void* value);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad1[0x50 - 0x28];
};

struct MessageData {
    int unk0;
    void* object;
    int value;
};

namespace GUI {
class GUILevelUp {
public:
    bool HandleMessage_CharGenSelectLevelupClassMessage(MessageData* msg);
};
}

// FUNCTION: 0x00733DD0
bool GUI::GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage(MessageData* msg)
{
    CCModule* module = g_clientExoApp->GetModule();
    void* obj = module->field_0x4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->unk24 = obj;
    ev->SetObject(0, msg->object);
    ev->unk20 = 0x34;
    ev->SetInteger(0, msg->value);
    g_clientExoApp->aiMaster->DeliverNow(obj, obj, 10, ev);
    return true;
}
