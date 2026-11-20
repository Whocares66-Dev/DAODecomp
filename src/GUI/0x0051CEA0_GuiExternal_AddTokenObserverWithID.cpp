namespace std {
class wstring {
public:
    union {
        wchar_t* ptr;
        wchar_t buf[9];
    } bx;
    unsigned int mysize;
    unsigned int myres;
    wstring(const char* s);
    ~wstring();
};
}

class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        const char* string;
    };
    GFxValue(int t, double n) : type(t), number(n) {}
    double GetNumber() const { return number; }
    const char* GetString() const { return string; }
};

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

class GuiMovieView {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b();
    virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29();
    virtual bool SetValue(const GFxValue& v);  // slot 42 (+0xa8)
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

class GuiMovie {
public:
    unsigned int AddTokenObserverWithID(unsigned int id, std::wstring* tokenPath, float delay);
    Ptr GetMovieView();
};

class GuiExternal {
public:
    static void AddTokenObserverWithID(GuiMovie* movie, const GFxValue* args, unsigned argc);
};

// FUNCTION: 0x0051CEA0
void GuiExternal::AddTokenObserverWithID(GuiMovie* movie, const GFxValue* args, unsigned argc) {
    unsigned int id = (unsigned int)args[0].GetNumber();
    std::wstring tokenPath(args[1].GetString());
    float delay = 0.0f;
    if (argc > 2) {
        delay = (float)args[2].GetNumber();
    }
    movie->AddTokenObserverWithID(id, &tokenPath, delay);
    movie->GetMovieView().p->SetValue(GFxValue(3, (double)id));
}
