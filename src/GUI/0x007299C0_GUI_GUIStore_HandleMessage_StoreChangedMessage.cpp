namespace SmartData {
class Attribute {
public:
    void* Get();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIStore : public GUIScene {
public:
    int pad0[0x34];
    SmartData::Attribute attr;
    bool HandleMessage_StoreChangedMessage(void* msg);
};
}

// FUNCTION: 0x007299C0
bool GUI::GUIStore::HandleMessage_StoreChangedMessage(void* msg)
{
    SmartData::Attribute* a = &attr;
    if (a->Get() != 0) {
        void** p = ((Stub*)a)->GetAddress_0xC(0);
        ((FilteredGroupedItemView*)*p)->Refresh();
        a->v9();
    }
    return true;
}
