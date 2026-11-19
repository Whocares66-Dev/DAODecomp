namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

void* __cdecl operator_new(unsigned int size);

class FilteredGroupedItemView {
public:
    char pad[0x88];
    FilteredGroupedItemView(void* itemSource);
    void SetFilterByKey(int key);
    int GetEntryCount();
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
    virtual void Set(void* v);
    int pad[3];
    void* Get();
};
class TokenStringObserver {
public:
    int pad[0x13];
    void Refresh();
};
class TokenStringNotifier {
public:
    int pad[0x13];
    void Refresh();
};
class TokenInner {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned Lookup(std::wstring* s);
};
class TokenManager {
public:
    int unk0;
    TokenInner inner;
    static TokenManager* Get();
    void* GetObject(unsigned int key);
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
    void* GetAddress_0xC();
};

// keeps its own CCPlaceable: C2229 class 'CCPlaceable' has an illegal zero-sized array
class CCPlaceable {
public:
    char pad[0x678];
    SmartData::Attribute inventory;
    void PlayOpenContainerSound();
};

struct ItemLocation {
    char pad[8];
    SmartData::Attribute a8;
    char pad2[0x18 - 0x18 + 0];
};

struct Inv {
    char pad[8];
    SmartData::Attribute a8;
    SmartData::Attribute a18;
    __forceinline void* Items() { return a8.Get(); }
    __forceinline void* Items2() { return a18.Get(); }
};

class CCParty {
public:
    char pad[0x20c];
    Inv* inventory;
};

class CClientExoApp {
public:
    char pad[0x158];
    char* guiSystem;
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace GUI {
class ScaleformManager {
public:
    void* FindMovie(void* addr);
};

// keeps its own GUIPaperdoll: C2621 member 'GUI::GUIPaperdoll::attr' of union 'GUI::GUIPaperdoll::<unnamed-tag>' has copy constructor
class GUIPaperdoll {
public:
    char pad[0x320 - 4];
    GUIPaperdoll(int a, int b);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    void RegisterTokens();
    void RefreshTokens();
    void Refresh(int c, int a, int b);
    void BindToMovie(void* m);
    void SetMode(int m);
};

class GUIScene {
public:
    virtual void vf0();
    char pad[0x74 - 4];
    Stub filename;
    char pad2[0xc0 - 0x75];
    void OnShow();
};

class GUIInventory : public GUIScene {
public:
    GUIPaperdoll* paper;
    SmartData::TokenStringObserver n0C4;
    SmartData::TokenStringObserver n110;
    SmartData::TokenStringObserver n15C;
    SmartData::TokenStringObserver n1A8;
    char pad3[0x1fc - 0x1f4];
    SmartData::Attribute attr1FC;
    SmartData::Attribute attr20C;
    SmartData::Attribute attr21C;
    SmartData::Attribute attr22C;
    SmartData::Attribute attr23C;
    void OnShow();
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// FUNCTION: 0x00731280
void GUI::GUIInventory::OnShow()
{
    if (paper != 0) {
        paper->vf4(1);
        paper = 0;
    }
    SmartData::Attribute* a22 = &attr22C;
    SmartData::Attribute* a1;
    if (!((Stub*)a22)->GetByte_0xC()) {
        paper = new GUIPaperdoll(0x10e, 0x1cb);
        paper->RegisterTokens();
        paper->RefreshTokens();
        paper->vf2();
    }
    if (attr1FC.Get() == 0) {
        FilteredGroupedItemView* v = new FilteredGroupedItemView(g_clientExoApp->GetParty()->inventory->Items());
        attr1FC.Set(v);
        n0C4.Refresh();
    }
    if (attr20C.Get() == 0) {
        FilteredGroupedItemView* v = new FilteredGroupedItemView(g_clientExoApp->GetParty()->inventory->Items2());
        attr20C.Set(v);
        n110.Refresh();
    }
    attr23C.Set(0);
    if (((Stub*)a22)->GetByte_0xC()) {
        a1 = &attr21C;
        if (a1->Get() == 0) {
            CCPlaceable* pl;
            {
                std::wstring name(L"Container");
                SmartData::TokenManager* tm = SmartData::TokenManager::Get();
                void* o = tm->GetObject(tm->inner.Lookup(&name));
                pl = o ? (CCPlaceable*)((char*)o - 0x18) : 0;
            }
            if (pl != 0) {
                a1->Set(new FilteredGroupedItemView(pl->inventory.Get()));
                pl->PlayOpenContainerSound();
                ((FilteredGroupedItemView*)a1->Get())->SetFilterByKey(6);
                int a = ((FilteredGroupedItemView*)a1->Get())->GetEntryCount();
                ((FilteredGroupedItemView*)a1->Get())->SetFilterByKey(0);
                int b = ((FilteredGroupedItemView*)a1->Get())->GetEntryCount();
                if (a == b)
                    attr23C.Set((void*)1);
                n15C.Refresh();
            }
        }
    }
    n1A8.Refresh();
    GUIScene::OnShow();
    void* movie = g_scaleformManager->FindMovie(filename.GetAddress_0xC());
    CClientExoApp* app = g_clientExoApp;
    if (app->guiSystem != 0) {
        int c = app->GetCreatureById((unsigned)((SmartData::Attribute*)(app->guiSystem + 0x15c))->Get());
        if (paper != 0) {
            paper->Refresh(c, 0, 1);
            paper->BindToMovie(movie);
            paper->SetMode(0);
        }
    }
}
