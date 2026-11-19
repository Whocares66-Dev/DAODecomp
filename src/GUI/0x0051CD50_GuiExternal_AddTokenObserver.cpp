#include <windows.h>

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

class GuiMovie;
class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    double number;
    GFxValue(int t, double n) : type(t), number(n) {}
};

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
    virtual void SetValue(const GFxValue& v);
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
    unsigned int AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra);
    Ptr GetMovieView();
};

struct TokenInfo {
    char pad0[8];
    const char* label;
    char pad1[0xc];
    const char* extra;
    char pad2[0xc];
    const char* tokenPath;
};

class GuiExternal {
public:
    static void AddTokenObserver(GuiMovie* movie, const TokenInfo* info);
};

// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie* movie, const TokenInfo* info) {
    const char* lb = info->label;
    std::wstring label(lb);
    const char* ex = info->extra;
    std::wstring extra(ex);
    const char* tp = info->tokenPath;
    std::wstring tokenPath(tp);
    unsigned int r = movie->AddTokenObserver(&label, &tokenPath, &extra);
    movie->GetMovieView().p->SetValue(GFxValue(3, (double)r));
}
