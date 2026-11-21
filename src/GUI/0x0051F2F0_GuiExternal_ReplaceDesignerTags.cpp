namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void resize(unsigned n);
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned size;
    unsigned res;
    wchar_t* c_str() {
        wchar_t* p = bx.ptr;
        if (res < 8) p = bx.buf;
        return p;
    }
};
}

class GUTF8Util {
public:
    static int __stdcall GetLength(const char* utf8, int bytes);
    static void __stdcall DecodeString(unsigned short* dst, const char* utf8, int bytes);
};

class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        const wchar_t* str;
        const char* string;
        double number;
    };
    const char* GetString() const { return string; }
    GFxValue(int t, const wchar_t* s) {
        str = s;
        type = t;
    }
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
    struct RefObj {
        int unk0;
        void (__fastcall *fn4)(GuiMovieView* self, int zero);
    }* refObj8;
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

void ReplaceDesignerTags(std::wstring& s);

class GuiExternal {
public:
    static void ReplaceDesignerTags(GuiMovie* movie, const GFxValue* args, unsigned argc);
};

// FUNCTION: 0x0051F2F0
void GuiExternal::ReplaceDesignerTags(GuiMovie* movie, const GFxValue* args, unsigned argc)
{
    int n = GUTF8Util::GetLength(args->GetString(), -1);
    std::wstring s;
    s.resize(n);
    const char* text = args->GetString();
    wchar_t* dst = s.c_str();
    GUTF8Util::DecodeString((unsigned short*)dst, text, -1);
    ::ReplaceDesignerTags(s);
    movie->GetMovieView().p->SetValue(GFxValue(5, s.c_str()));
}

