#include "ECBase/ECString.h"

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int flag);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(void* item);
    int pad[3];
    void* Get();
};

class TokenStringObserver {
public:
    int pad[4];
    void Refresh();
};

class TokenData {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned GetKey(ECBase::ECString* name);
};

class TokenManager {
public:
    char pad0[4];
    TokenData data;
    void* GetObject(unsigned int key);
    static TokenManager* Get();
};
}

class FilteredGroupedItemView {
public:
    char pad[0x88];
    FilteredGroupedItemView(void* item);
};

class Inventory {
public:
    char pad0[8];
    SmartData::Attribute ItemLocation_data;
    __forceinline void* GetItems() { return ItemLocation_data.Get(); }
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void OnShow();
    virtual void Close();
};

class GUIStore : public GUIScene {
public:
    virtual void OnShow();
    char pad0[0xbc];
    SmartData::Attribute attr;
    SmartData::Attribute attr2;
    SmartData::TokenStringObserver obs0;
    int pad2[15];
    SmartData::TokenStringObserver obs1;
};
}

// A token object found by name: the name is the caller's temporary.
static __forceinline char* GetTokenInstance(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    void* obj = tm->GetObject(tm->data.GetKey(const_cast<ECBase::ECString*>(&name)));
    return obj != 0 ? (char*)obj - 0x18 : 0;
}

// FUNCTION: 0x007296B0
void GUI::GUIStore::OnShow()
{
    if (attr.Get() == 0) {
        FilteredGroupedItemView* v = new FilteredGroupedItemView(
            g_clientExoApp->GetParty()->inventory->GetItems());
        attr.vf21(v);
        obs0.Refresh();
    }
    if (attr2.Get() == 0) {
        char* inst = GetTokenInstance(L"Store");
        if (inst != 0) {
            FilteredGroupedItemView* v = new FilteredGroupedItemView(
                ((SmartData::Attribute*)(inst + 0x444))->Get());
            attr2.vf21(v);
            obs1.Refresh();
        }
    }
    GUIScene::OnShow();
}

