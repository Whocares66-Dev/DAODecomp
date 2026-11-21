namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t c, unsigned off) const;
    wstring substr(unsigned off, unsigned count) const;
    char data[0x1c];
};
}

class String {
public:
    int WideToLong();
};

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    unsigned char EnsureResolved();
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

struct FSValue {
    int type;
    int unk4;
    const wchar_t* text;
    int pad[4];
    FSValue(int t, const wchar_t* s) : type(t), text(s) {}
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(const FSValue& value);
};

extern const wchar_t DAT_00adef14[];

class GuiFSCommand {
public:
    static void GetTlkString(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051EAE0
void GuiFSCommand::GetTlkString(GuiMovie* movie, const char* text)
{
    std::wstring str(text);
    unsigned pos = str.find(0x20, 0);
    int id = ((String*)&str.substr(0, pos))->WideToLong();
    std::wstring rest = str.substr(pos + 1, 0xffffffff);
    LocString loc(id);
    void* t = loc.GetText();
    unsigned char ok = loc.EnsureResolved();
    if (ok) { movie->SetFSCommandReturnValue(FSValue(5, (*(unsigned*)((char*)t + 0x18) >= 8 ? *(const wchar_t**)((char*)t + 4) : (const wchar_t*)((char*)t + 4)))); } else { movie->SetFSCommandReturnValue(FSValue(5, DAT_00adef14)); }
}
