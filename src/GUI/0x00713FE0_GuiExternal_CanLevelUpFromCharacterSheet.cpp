class GuiMovieView;

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

class GuiMovieView {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void SetValue(const struct GFxValue& v);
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

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        bool boolean;
    };
};

class GuiMovie {
public:
    Ptr GetMovieView();
};

class CCCreature {
public:
    bool CanLevelUp();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class GuiExternal {
public:
    static void CanLevelUpFromCharacterSheet(GuiMovie* movie, const double* arg, int mode);
};

// FUNCTION: 0x00713FE0
void GuiExternal::CanLevelUpFromCharacterSheet(GuiMovie* movie, const double* arg, int mode) {
    if (mode == 1) {
        CClientExoApp* app = g_clientExoApp;
        unsigned int id = (unsigned int)(int)arg[1];
        CCCreature* c = app->GetCreatureById(id);
        if (c != 0) {
            GFxValue v;
            v.type = 0;
            bool b = c->CanLevelUp();
            v.type = 2;
            v.boolean = b;
            movie->GetMovieView().p->SetValue(v);
        }
    }
}
