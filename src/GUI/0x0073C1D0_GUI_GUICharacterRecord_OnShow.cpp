// Candidate for 0x0073C1D0 GUI::GUICharacterRecord::OnShow.

class ObjectIDMemberLookup;
namespace SmartData {
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute {
public:
    int pad[4];
    Attribute(void* v);
    ~Attribute() throw();
    void* Get() throw();
};
}

namespace GUI {
class Stub {
public:
    int unk0;
    void* GetAddress_0xC();
};

class ScaleformManager {
public:
    void* FindMovie(void* name);
};

class GUIPaperdoll {
public:
    GUIPaperdoll(int a, int b);
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual ~GUIPaperdoll();
    char pad0[0x320 - 4];
    void RegisterTokens();
    void RefreshTokens();
    void Refresh(int creature, bool a, bool b);
    void BindToMovie(void* movie);
    void SetMode(int mode);
};

class GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    char pad0[0x74 - 4];
    Stub filename;
    char pad1[0xc0 - 0x78];
};

class GUICharacterRecord : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUICharacterRecord();
    virtual void OnShow();
    virtual void Close();
    GUIPaperdoll* paperdoll;
};
}

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(unsigned int idx, unsigned int id);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad2[0x50 - 0x28];
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
    char pad1[0x1ac - 0x15c];
    AIMaster* aiMaster;
    CCModule* GetModule();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x0073C1D0
void GUI::GUICharacterRecord::OnShow()
{
    int local24;
    unsigned int id;
    void* sys = g_clientExoApp->guiSystem;
    id = (unsigned int)(sys != 0 ? (SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)sys + 0x15c)
        : (SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)&SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(&(local24 = -1)))->Get();
    local24 = g_clientExoApp->GetCreatureById(id);
    if (g_clientExoApp != 0) {
        if (g_clientExoApp->GetModule() != 0) {
            CCModule* m = g_clientExoApp->GetModule();
            void* pv = ((SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)&m->field4)->Get();
            CScriptEvent* ev = new CScriptEvent();
            ev->unk20 = 0x5f;
            ev->unk24 = pv;
            ev->SetObject(0, id);
            AIMaster* am = g_clientExoApp->aiMaster;
            if (am != 0) {
                am->DeliverNow(pv, pv, 10, ev);
            }
        }
    }
    if (paperdoll != 0) {
        delete paperdoll;
        paperdoll = 0;
    }
    paperdoll = new GUIPaperdoll(0x10e, 0x1cb);
    paperdoll->RegisterTokens();
    paperdoll->s2();
    paperdoll->RefreshTokens();
    GUIScene::OnShow();
    void* name = filename.GetAddress_0xC();
    void* movie = g_scaleformManager->FindMovie(name);
    paperdoll->Refresh(local24, 0, 1);
    paperdoll->BindToMovie(movie);
    paperdoll->SetMode(0);
}

