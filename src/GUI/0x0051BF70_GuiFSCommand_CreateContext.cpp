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

class InputModes {
public:
    static InputModes* Get();
    void DefineGroup(const std::wstring& name);
};

class GuiFSCommand {
public:
    static void CreateContext(int unused, const char* text);
};

// FUNCTION: 0x0051BF70
void GuiFSCommand::CreateContext(int unused, const char* text)
{
    std::wstring name(text);
    InputModes::Get()->DefineGroup(name);
}
