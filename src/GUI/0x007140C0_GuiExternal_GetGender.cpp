class GuiMovieView;

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

#pragma pack(push, 4)
struct GFxValue {
    GFxValue(int t, double d) : type(t) { number = d; }
    int type;
    int unk4;
    union {
        double number;
        bool boolean;
    };
};
#pragma pack(pop)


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
    GuiMovieView* operator->() const { return p; }
    ~Ptr() {
        if (p) p->refObj8->fn4(p, 0);
    }
};

class GuiMovie {
public:
    Ptr GetMovieView();
    __forceinline void SetReturnValue(const GFxValue& v) { GetMovieView()->SetValue(v); }
};

class CCCreature {
public:
    unsigned char GetGender();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct GuiCreatureRef {
    char pad0[8];
    double value;
    unsigned int GetUInt() const { return (unsigned int)value; }
};

class GuiExternal {
public:
    static void GetGender(GuiMovie* movie, const GuiCreatureRef* ref, unsigned int count);
};

// FUNCTION: 0x007140C0
void GuiExternal::GetGender(GuiMovie* movie, const GuiCreatureRef* ref, unsigned int count) {
    if (count >= 1) {
        CCCreature* c = g_clientExoApp->GetCreatureById(ref->GetUInt());
        int g = 0;
        if (c) g = c->GetGender();
        movie->SetReturnValue(GFxValue(3, (double)g));
    }
}
