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

class GUIInventory : public GUI::GUIScene {
public:
    int pad0[0x83];
    SmartData::Attribute attr20C;
    bool HandleMessage_PartyPlotItemsChangedMessage(void* msg);
};
}

// FUNCTION: 0x00731960
bool GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage(void* msg)
{
    SmartData::Attribute* a = &attr20C;
    if (a->Get() != 0) {
        void** p = ((Stub*)a)->GetAddress_0xC(0);
        ((FilteredGroupedItemView*)*p)->Refresh();
        a->vf9();
    }
    return true;
}
