// Candidate for 0x0051F410 GuiFSCommand::ReplaceDesignerTags.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    void FUN_004C3F90(unsigned n);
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

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

struct GFxValueStub {
    int type;
    int unk4;
    const wchar_t* str;
    int unkC;
};

void ReplaceDesignerTags(std::wstring* s);

class GuiFSCommand {
public:
    static void ReplaceDesignerTags(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051F410
void GuiFSCommand::ReplaceDesignerTags(GuiMovie* movie, const char* text)
{
    int n = GUTF8Util::GetLength(text, -1);
    std::wstring s;
    s.FUN_004C3F90(n);
    GUTF8Util::DecodeString((unsigned short*)s.c_str(), text, -1);
    ::ReplaceDesignerTags(&s);
    GFxValueStub v;
    const wchar_t* p = s.c_str();
    v.type = 5;
    v.str = p;
    movie->SetFSCommandReturnValue((int)&v);
}
