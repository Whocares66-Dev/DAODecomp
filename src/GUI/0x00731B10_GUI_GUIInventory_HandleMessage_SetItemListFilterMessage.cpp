class FilteredGroupedItemView {
public:
    void SetFilterByKey(int key);
};

class Stub {
public:
    FilteredGroupedItemView** GetAddress_0xC();
};

__declspec(noinline) FilteredGroupedItemView** Stub::GetAddress_0xC()
{
    return (FilteredGroupedItemView**)((char*)this + 0xC);
}

class EclipseGame {
public:
    static void* Get();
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

struct FilterMsg {
    int pad0;
    int key;
};

class GUIInventory : public GUI::GUIScene {
public:
    int pad0[0x7d];
    int field1F4;
    int unk1F8;
    SmartData::Attribute attr1FC;
    bool HandleMessage_SetItemListFilterMessage(FilterMsg* msg);
};
}

// FUNCTION: 0x00731B10
bool GUI::GUIInventory::HandleMessage_SetItemListFilterMessage(FilterMsg* msg)
{
    if (attr1FC.Get() != 0) {
        (**((Stub*)&attr1FC)->GetAddress_0xC()).SetFilterByKey(msg->key);
        attr1FC.vf9();
    }
    if (EclipseGame::Get() != 0) {
        if (field1F4 != msg->key) {
            field1F4 = msg->key;
        }
    }
    return true;
}
