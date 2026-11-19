class Stub {
public:
    void* GetAddress_0xC();
};

class Sub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int);
};

class ExoObj {
public:
    char pad0[0xc8];
    Sub sub;
};

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual ExoObj* vf60(int);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

struct IntRange {
    int unk0;
    int* first;
    int* last;
};

class SaveLoadProxy {
public:
    char pad0[0x150];
    Stub field_0x150;
    void RefreshHeroes(int);
    bool HandleMessage_RefreshHeroesForImportMessage(int message);
};

// FUNCTION: 0x006D08A0
bool SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage(int message)
{
    RefreshHeroes(1);
    IntRange* r = (IntRange*)field_0x150.GetAddress_0xC();
    int* first = r->first;
    int n = first == 0 ? 0 : r->last - first;
    if (n != 0) {
        return true;
    }
    ExoObj* o = g_clientExoApp->guiSystem->vf60(1);
    if (o != 0) {
        o->sub.vf54(0);
    }
    return true;
}
