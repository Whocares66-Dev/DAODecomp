// Candidate for 0x0051D4B0 GuiFSCommand::FormatFloat. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t ch, unsigned off);
    wstring substr(unsigned off, unsigned count);
    int pad0;
    union Bx {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned size;
    unsigned capacity;
};
}

class String {
public:
    int WideToLong();
};

class DateTimeLocalization {
public:
    static bool FormatNumber(std::wstring* number, std::wstring* out, int decimals);
};

struct FSCommandValue {
    int type;
    int unk4;
    const wchar_t* str;
    int unkC;
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void FormatFloat(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051D4B0
void GuiFSCommand::FormatFloat(GuiMovie* movie, const char* text)
{
    std::wstring str(text);
    unsigned pos = str.find(L' ', 0);
    std::wstring first = str.substr(0, pos);
    std::wstring rest = str.substr(pos + 1, 0xffffffff);
    std::wstring result;
    int decimals = ((String*)&first)->WideToLong();
    DateTimeLocalization::FormatNumber(&rest, &result, decimals);
    const wchar_t* s = result.bx.ptr;
    if (result.capacity < 8)
        s = result.bx.buf;
    FSCommandValue v;
    v.type = 5;
    v.str = s;
    movie->SetFSCommandReturnValue((int)&v);
}
