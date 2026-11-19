namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t ch, unsigned pos);
    wstring substr(unsigned pos, unsigned count);
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class InputModeGroup {
public:
    void Bar(void* text);
};

class InputModes {
public:
    static void* Get();
    InputModeGroup* Group(void* name);
};

class GuiFSCommand {
public:
    static void BlockGameMessage(int unused, const char* text);
};

// FUNCTION: 0x0051C2A0
void GuiFSCommand::BlockGameMessage(int unused, const char* text)
{
    std::wstring full(text);
    unsigned pos = full.find(0x20, 0);
    std::wstring first = full.substr(0, pos);
    std::wstring second = full.substr(pos + 1, 0xffffffff);
    ((InputModes*)InputModes::Get())->Group(&first)->Bar(&second);
}
