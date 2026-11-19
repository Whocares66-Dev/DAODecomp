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
    unsigned char* Group();
};

class GuiFSCommand {
public:
    static void BlockGameStatesByDefault(int unused, const char* text);
};

// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char* text)
{
    std::wstring local(text);
    InputModes::Get(local)->Group()[1] = 1;
}
