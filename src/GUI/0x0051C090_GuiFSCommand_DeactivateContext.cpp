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
    void Pop(const std::wstring& name);
};

class GuiFSCommand {
public:
    static void DeactivateContext(int unused, const char* name);
};

// FUNCTION: 0x0051C090
void GuiFSCommand::DeactivateContext(int unused, const char* name)
{
    std::wstring local(name);
    InputModes::Get()->Pop(local);
}
