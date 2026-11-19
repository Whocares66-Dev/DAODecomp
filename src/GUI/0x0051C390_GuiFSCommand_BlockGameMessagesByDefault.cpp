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
    static InputModes* __stdcall Get(const std::wstring& name);
    bool* Group();
};

class GuiFSCommand {
public:
    static void BlockGameMessagesByDefault(int unused, const char* text);
};

// FUNCTION: 0x0051C390
void GuiFSCommand::BlockGameMessagesByDefault(int unused, const char* text)
{
    std::wstring local(text);
    InputModes* modes = InputModes::Get(local);
    bool* flag = modes->Group();
    *flag = true;
}
