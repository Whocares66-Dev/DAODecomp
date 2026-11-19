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

template <class T>
class vector {
public:
    void push_back(const T& value);
private:
    int pad[4];
};
}

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, std::wstring* name);
};

class GuiFSCommand {
public:
    static void PushContext(int unused, const char* text);
};

extern std::vector<std::wstring> g_guiContextStack;

// FUNCTION: 0x005205A0
void GuiFSCommand::PushContext(int unused, const char* text)
{
    std::wstring name(text);
    {
        std::wstring entry(text);
        g_guiContextStack.push_back(entry);
    }
    char flag[4];
    *(int*)flag = 1;
    ((InputModes*)InputModes::Get())->Activate((int*)flag, &name);
}
