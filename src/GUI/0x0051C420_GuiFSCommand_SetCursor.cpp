// Candidate for 0x0051C420 GuiFSCommand::SetCursor. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class GuiCursorHost {
public:
    int pad0[0xe4 / 4];
    std::wstring cursor;
};

class GuiFSCommand {
public:
    static void SetCursor(GuiCursorHost* host, const char* text);
};

// FUNCTION: 0x0051C420
void GuiFSCommand::SetCursor(GuiCursorHost* host, const char* text)
{
    std::wstring local(text);
    host->cursor = local;
}
