// Candidate for 0x0051B3A0 GuiFSCommand::Warning. Check: python tools/daocheck.py <this file>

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

class GuiFSCommand {
public:
    static void Warning(int unused, const char* text);
};

// FUNCTION: 0x0051B3A0
void GuiFSCommand::Warning(int unused, const char* text)
{
    std::wstring local(text);
}
