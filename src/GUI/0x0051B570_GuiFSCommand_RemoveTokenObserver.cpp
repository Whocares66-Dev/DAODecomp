// Candidate for 0x0051B570 GuiFSCommand::RemoveTokenObserver. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class GuiMovie {
public:
    void RemoveTokenObserver(const std::wstring& label);
};

class GuiFSCommand {
public:
    static void RemoveTokenObserver(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x0051B570
void GuiFSCommand::RemoveTokenObserver(GuiMovie* movie, const char* name)
{
    movie->RemoveTokenObserver(std::wstring(name));
}
