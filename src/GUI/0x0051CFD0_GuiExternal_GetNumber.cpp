#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* s);
    ~wstring();
};
}

namespace SmartData {
extern int g_nullAttribute;
class Attribute {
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
    virtual double GetNumber();
};
class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(std::wstring* name, int zero);
};
}

__forceinline SmartData::Attribute* FindAttribute(const char* text) {
    std::wstring name(text);
    return SmartData::TokenManager::Get()->Find(&name, 0);
}

class GFxMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        const char* str;
    };
    GFxValue(int t, double n) : type(t), number(n) {}
    GFxValue() : type(1) { *(int*)&number = 0; }
};

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GFxMovieView* self, int zero);
};

class GFxMovieView {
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

template<class T> class GPtr {
public:
    T* p;
    T* operator->() const { return p; }
    ~GPtr() {
        if (p) p->refObj8->fn4(p, 0);
    }
};

class GuiMovie {
public:
    GPtr<GFxMovieView> GetMovieView();
};

class GuiExternal {
public:
    static void GetNumber(GuiMovie* movie, const GFxValue* args, int argc);
};

// FUNCTION: 0x0051CFD0
void GuiExternal::GetNumber(GuiMovie* movie, const GFxValue* args, int argc) {
    if (argc == 1 && args->type == 4) {
        SmartData::Attribute* attr = FindAttribute(args->str);
        if (attr != 0 && attr != (SmartData::Attribute*)&SmartData::g_nullAttribute) {
            movie->GetMovieView()->SetValue(GFxValue(3, attr->GetNumber()));
        } else {
            GFxValue a;
            movie->GetMovieView()->SetValue(a);
        }
    } else {
        GFxValue b;
        movie->GetMovieView()->SetValue(b);
    }
}
