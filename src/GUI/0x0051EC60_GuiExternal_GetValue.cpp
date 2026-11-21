#include <windows.h>

namespace std {
class wstring {
public:
    int prefix;
    union {
        wchar_t* ptr;
        struct { int a,b,c,d; } buf;
    } bx;
    unsigned int mysize;
    unsigned int myres;
    const wchar_t* c_str() const { return myres >= 8 ? bx.ptr : (const wchar_t*)&bx.buf; }
    wstring(const char* s);
    // Inline forwarding overload preserves the original constructor call setup.
    __forceinline wstring(const char* s, int) { this->std::wstring::wstring(s); }
    ~wstring();
};
}

class GuiMovie;
class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        bool boolean;
        const wchar_t* str;
    };
    GFxValue(const wchar_t* s) : type(5), str(s) {}
    GFxValue() {}
};

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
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

class GuiMovie {
public:
    Ptr GetMovieView();
};

namespace SmartData {
class Attribute {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual std::wstring GetString();
};
class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(std::wstring* name, void* hint);
};
extern char g_nullAttribute;
}

struct GFxArg {
    int type;
    int unk4;
    const char* str;
};

class GuiExternal {
public:
    static void GetValue(GuiMovie* movie, const GFxArg* arg, int mode);
};

// FUNCTION: 0x0051EC60
void GuiExternal::GetValue(GuiMovie* movie, const GFxArg* arg, int mode) {
    if (mode == 1 && arg->type == 4) {
        SmartData::Attribute* attr;
        {
            std::wstring label(arg->str, 0);
            attr = SmartData::TokenManager::Get()->Find(&label, 0);
        }
        if (attr && attr != (SmartData::Attribute*)&SmartData::g_nullAttribute) {
            movie->GetMovieView().p->SetValue(GFxValue(attr->GetString().c_str()));
        } else {
            GFxValue outer;
            outer.type = 1;
            outer.str = 0;
            movie->GetMovieView().p->SetValue(outer);
        }
    } else {
        GFxValue v;
        v.type = 1;
        v.str = 0;
        movie->GetMovieView().p->SetValue(v);
    }
}

