#include <windows.h>

class GuiMovieView;

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        bool boolean;
    };
};

class GuiMovieView {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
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
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void SetValue(const GFxValue& v);  // slot 42 (+0xa8)
    int pad4;
    RefObj* refObj8;
};

class Ptr {
public:
    GuiMovieView* p;
    ~Ptr() {
        if (p) p->refObj8->fn4(p, 0);
    }
};

class CCItem {
public:
    bool IgnoresRequirements();
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class GuiMovie {
public:
    Ptr GetMovieView();
};

struct GuiItemRef {
    char pad0[8];
    double value;
};

class GuiExternal {
public:
    static void IgnoreItemRequirements(GuiMovie* movie, const GuiItemRef* ref, int flag);
};

// FUNCTION: 0x00713F00
void GuiExternal::IgnoreItemRequirements(GuiMovie* movie, const GuiItemRef* ref, int flag) {
    if (flag == 1) {
        double d = ref->value;
        CClientExoApp* app = g_clientExoApp;
        unsigned int id = (unsigned int)d;
        CCItem* item = (CCItem*)app->GetItemById(id);
        if (item) {
            GFxValue v;
            v.type = 0;
            bool ign = item->IgnoresRequirements();
            v.type = 2;
            v.boolean = ign;
            movie->GetMovieView().p->SetValue(v);
        }
    }
}
