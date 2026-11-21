// Candidate for 0x006291C0 Notifications::AddUberAbilityAlert.

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

class Stub {
public:
    int unk;
    void* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    int Get();
    int pad[4];
};
}

class AlertTypeSetter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void SetType(int type);
};

class Alert;

class NotifList {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    std::vector<Alert*>* GetAddress_0xC();
};

class Alert {
public:
    Alert();
    int pad0[0x58 / 4];
    AlertTypeSetter s58;      // +0x58
    int pad1[(0x68 - 0x5C) / 4];
    AlertTypeSetter s68;      // +0x68
    int pad2[(0x78 - 0x6C) / 4];
    AlertTypeSetter s78;      // +0x78
    int pad3[(0x84 - 0x7C) / 4];
    NotifList list84;         // +0x84
    int pad4[(0x100 - 0x88) / 4];
    AlertTypeSetter s100;     // +0x100
    int pad5[(0x128 - 0x104) / 4];
    AlertTypeSetter s128;     // +0x128
    int pad6[(0x160 - 0x12C) / 4];
    AlertTypeSetter s160;     // +0x160
    int pad7[(0x180 - 0x164) / 4];
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t buf[12];
    int pad[2];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    int unk0;
    int unk4;
    std::wstring text;
};

class GuiAbilityRecord {
public:
    int pad0[0xd0 / 4];
    Stub s0d0;                       // +0xd0
    int pad1[(0x1b8 - 0xd4) / 4];
    SmartData::Attribute a1b8;       // +0x1b8
    SmartData::Attribute a1c8;       // +0x1c8
};

class GuiAbilityRecords {
public:
    static GuiAbilityRecord* Find(unsigned int id);
};

class CreatureObj {
public:
    int pad0[0x4c0 / 4];
    Stub s4c0;                       // +0x4c0
};

class CClientExoApp {
public:
    CreatureObj* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);

inline void* operator new(unsigned int, void* p) { return p; }

class Notifications {
public:
    int pad0[0x84 / 4];
    NotifList uberAlerts;
    void AddUberAbilityAlert(int abilityId, unsigned int a2, unsigned int a3);
    __forceinline void Setup(Alert* __restrict pAVar5, Alert* a, GuiAbilityRecord* rec, int abilityId, unsigned int a3);
};

// FUNCTION: 0x006291C0
void Notifications::AddUberAbilityAlert(int abilityId, unsigned int a2, unsigned int a3)
{
    Alert* pAVar5 = 0;
    GuiAbilityRecord* rec = GuiAbilityRecords::Find(a3);
    if (rec != 0) {
        if (rec->a1b8.Get() != 0xc) {
            Alert* a = new Alert();
            pAVar5 = a;
            Setup(pAVar5, a, rec, abilityId, a3);
        }
    }
}

void Notifications::Setup(Alert* __restrict pAVar5, Alert* a, GuiAbilityRecord* rec, int abilityId, unsigned int a3)
{
            pAVar5->s58.SetType(7);
            pAVar5->s68.SetType(abilityId);
            pAVar5->s160.SetType(a3);
            CreatureObj* creature = g_clientExoApp->GetCreatureById(abilityId);
            if (creature != 0) {
                void* p = creature->s4c0.GetAddress_0xC();
                pAVar5->s78.SetType((int)p);
            }
            unsigned int stringId = rec->a1c8.Get();
            LocString ls(stringId);
            void* pvVar3 = rec->s0d0.GetAddress_0xC();
            void* pvVar4 = ls.GetText();
            pAVar5->s100.SetType((int)pvVar4);
            pAVar5->s128.SetType((int)pvVar3);
            std::vector<Alert*>* v = uberAlerts.GetAddress_0xC();
            v->push_back(a);
            uberAlerts.Refresh();
}
