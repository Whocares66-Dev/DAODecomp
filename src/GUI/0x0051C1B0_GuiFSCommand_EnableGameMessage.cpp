namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t c, unsigned pos) const;
    wstring substr(unsigned pos, unsigned len) const;
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class InputModeGroup {
public:
    void Allow(const std::wstring& name);
};

class InputModes {
public:
    static InputModes* Get();
    InputModeGroup* Group(const std::wstring& name);
};

class GuiFSCommand {
public:
    static void EnableGameMessage(int unused, const char* text);
};

// FUNCTION: 0x0051C1B0
void GuiFSCommand::EnableGameMessage(int unused, const char* text)
{
    std::wstring full(text);
    unsigned sp = full.find(0x20, 0);
    std::wstring a = full.substr(0, sp);
    std::wstring b = full.substr(sp + 1, -1);
    InputModes::Get()->Group(a)->Allow(b);
}
