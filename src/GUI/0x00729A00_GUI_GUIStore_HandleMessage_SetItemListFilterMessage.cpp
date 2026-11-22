#include "SetItemListFilterMessage.h"  // verified class header (tools/adopt.py)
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
    int pad1[3];
    SmartData::Attribute attr2;
    bool HandleMessage_SetItemListFilterMessage(void* message);
};
}

// FUNCTION: 0x00729A00
bool GUI::GUIStore::HandleMessage_SetItemListFilterMessage(void* message)
{
    SetItemListFilterMessage* m = (SetItemListFilterMessage*)message;
    if (attr.Get() != 0) {
        (**((Stub*)&attr)->GetAddress_0xC()).SetFilterByKey(m->unk4);
        attr.vf9();
    }
    if (attr2.Get() != 0) {
        (**((Stub*)&attr2)->GetAddress_0xC()).SetFilterByKey(m->unk4);
        attr2.vf9();
    }
    return true;
}
