#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class O> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    void* Get();
    std::wstring* GetAddress_0xC();
};
}

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class CCCreature;
class CCParty {
public:
    void SetHero(CCCreature* creature);
};

class CDataArrays {
public:
    char pad0[0x20];
    int unk20;
    int unk24;
    void SetObject(int index, int value);
    void SetString(int index, std::wstring* s);
};

class CScriptEvent : public CDataArrays {
public:
    char pad1[0x28];
    CScriptEvent();
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, CDataArrays* ev);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster1AC;
    CCModule* GetModule();
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICharGen {
public:
    char pad0[0xe8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE8;
    bool HandleMessage_CharGenSelectNameMessage(int* msg);
};
}

// FUNCTION: 0x00736F00
bool GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage(int* msg)
{
    void* pvVar4 = (void*)-1;
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        pvVar4 = m->field_0x4.Get();
    }
    std::wstring* pw = attrE8.GetAddress_0xC();
    if (*(int*)((char*)pw + 0x14) == 0) {
        {
            std::wstring hero("Hero");
            *attrE8.GetAddress_0xC() = hero;
        }
        attrE8.vf9();
    }
    CScriptEvent* ev = new CScriptEvent();
    ev->unk24 = (int)pvVar4;
    ev->SetObject(0, msg[1]);
    ev->unk20 = 0x31;
    ev->SetString(0, attrE8.GetAddress_0xC());
    g_clientExoApp->aiMaster1AC->DeliverNow((int)pvVar4, (int)pvVar4, 10, ev);
    CClientExoApp* app = g_clientExoApp;
    CCCreature* creature = g_clientExoApp->GetCreatureById(msg[1]);
    app->GetParty()->SetHero(creature);
    return true;
}
