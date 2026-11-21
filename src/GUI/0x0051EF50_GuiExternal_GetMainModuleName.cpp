#include <windows.h>

namespace std {
class wstring {
public:
    int pad;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } bx;
    unsigned int mysize;
    unsigned int myres;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wchar_t* s);
};
}

class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        const wchar_t* str;
    };
    GFxValue(int t, const wchar_t* s) : type(t) { str = s; }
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
    Ptr GetMovieView();
};

class LocString {
public:
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    LocString(unsigned int stringId);
    const wchar_t* GetText();
};

class AddInRecord {
public:
    char pad0[0x15d];
    bool field15d;
    const wchar_t* GetLocalizedText();
};

class AddInsManager {
public:
    AddInRecord* Find(const std::wstring& key);
};
extern AddInsManager g_addInsManager;

struct GuiItemRef {
    char pad0[8];
    double value;
};

class GuiExternal {
public:
    static void GetMainModuleName(GuiMovie* movie, const GuiItemRef* ref, unsigned int flag);
};

__forceinline void SetMovieValue(GuiMovie* movie, const GFxValue& value) { movie->GetMovieView().p->SetValue(value); }
// FUNCTION: 0x0051EF50
void GuiExternal::GetMainModuleName(GuiMovie* movie, const GuiItemRef* ref, unsigned int flag) {
    std::wstring name;
    if (flag > 0) {
        double d = ref->value;
        if (d == 0.0) {
            name = LocString(0x63788).GetText();
        } else {
            double e = ref->value;
            if (e == 1.0) {
                AddInRecord* rec = g_addInsManager.Find(L"DAO_PRC_EP_1");
                if (rec != 0 && rec->field15d) {
                    name = rec->GetLocalizedText();
                }
            }
        }
    }
    const wchar_t* str = name.bx.ptr; if (name.myres < 8) str = name.bx.buf; SetMovieValue(movie, GFxValue(5, str));
}


