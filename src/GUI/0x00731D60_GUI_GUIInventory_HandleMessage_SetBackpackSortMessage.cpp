class CCParty {
public:
    void SetBackpackSort(int sort);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    void** GetAddress_0xC(int flag);
};

class FilteredGroupedItemView {
public:
    void Refresh();
};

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

class SmartObject {
public:
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
};

struct BackpackSortMessage {
    int unk0;
    int sort;
};

class GUIInventory : public GUI::GUIScene {
public:
    int pad0[0x7f];
    SmartData::Attribute attr1FC;
    bool HandleMessage_SetBackpackSortMessage(BackpackSortMessage* msg);
};
}

// FUNCTION: 0x00731D60
bool GUI::GUIInventory::HandleMessage_SetBackpackSortMessage(BackpackSortMessage* msg)
{
    SmartData::Attribute* a = &attr1FC;
    if (a->Get() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            party->SetBackpackSort(msg->sort);
            void** p = ((Stub*)a)->GetAddress_0xC(0);
            ((FilteredGroupedItemView*)*p)->Refresh();
            a->vf9();
        }
    }
    return true;
}
