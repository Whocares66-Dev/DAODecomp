// Candidate for 0x00729A70 GUI::GUIStore::HandleMessage_SetBackpackSortMessage. Check: python tools/daocheck.py <this file>

namespace SmartData {
class Attribute {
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
};
}

class Stub {
public:
    void** GetAddress_0xC(int flag);
};

class FilteredGroupedItemView {
public:
    void Refresh();
};

class CCParty {
public:
    void SetBackpackSort(int sort);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    void* GetClassInfo();
    char pad0[0xc0];
    SmartData::Attribute attr;
    bool HandleMessage_SetBackpackSortMessage(void* message);
};
}

// FUNCTION: 0x00729A70
bool GUI::GUIStore::HandleMessage_SetBackpackSortMessage(void* message)
{
    SmartData::Attribute* a = &attr;
    if (a->Get() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            party->SetBackpackSort(((int*)message)[1]);
            void** p = ((Stub*)a)->GetAddress_0xC(0);
            ((FilteredGroupedItemView*)*p)->Refresh();
            a->vf9();
        }
    }
    return true;
}
