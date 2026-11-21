namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(unsigned ch, unsigned pos);
    wstring substr(unsigned pos, unsigned len);
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class GuiMovie {
public:
    unsigned int AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra);
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void AddTokenObserver(GuiMovie* movie, const char* name);
};

struct FSValue {
    int type;
    int unk4;
    double value;
};

// FUNCTION: 0x0051B3E0
void GuiFSCommand::AddTokenObserver(GuiMovie* movie, const char* name)
{
    std::wstring whole(name);
    unsigned p = whole.find(0x20, 0);
    unsigned s = p + 1;
    unsigned q = whole.find(0x20, s);
    std::wstring a = whole.substr(0, p);
    std::wstring b = whole.substr(s, q - p - 1);
    std::wstring c = whole.substr(q + 1, 0xffffffff);
    int result = movie->AddTokenObserver(&a, &c, &b);
    FSValue v;
    v.type = 3;
    v.value = (double)(unsigned)result;
    movie->SetFSCommandReturnValue((int)&v);
}
